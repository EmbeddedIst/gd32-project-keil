//
// Created by angcyo on 2026-12-30 周三.
//


#include <stdio.h>
#include <string.h>
#include "app.h"
#include "fatfs_api.h"
#include "ff.h"
#include "gd32h7xx_misc.h"
#include "log.h"
/*!
    \brief      开启CPU缓存
    \param[in]  none
    \param[out] none
    \retval     none
*/
static void cache_enable(void) {
    /* enable i-cache */
    SCB_EnableICache();

    /* enable d-cache */
    SCB_EnableDCache();
}

/**
  * @brief  嵌套向量中断控制器组选择
  * @param  无
  * @note   在整个工程只需要调用一次来配置优先级分组
  * @retval 无
  */
static void NVIC_PriorityGroupConfig(void) {
    nvic_priority_group_set(NVIC_PRIGROUP_PRE4_SUB0);
}

static FATFS fs_list[FF_VOLUMES]; /* 每个逻辑盘一个文件系统对象 */
static BYTE work[FF_MAX_SS]; /* f_mkfs 工作区, 各盘共用 (不可并发调用) */
static FIL file; /* 文件对象 (可能含扇区缓冲, 不放栈上) */
static FILINFO file_info; /* 目录项信息 */
static char full_path[256]; /* mount + path 拼接结果 */

/** 整个工程只需执行一次的硬件配置 */
static void system_init_once(void) {
    static bool inited = false;
    if (inited) {
        return;
    }
    /*使能cache*/
    cache_enable();
    /* 嵌套向量中断控制器组选择 */
    /* 提示 NVIC_PriorityGroupConfig() 在整个工程只需要调用一次来配置优先级分组*/
    NVIC_PriorityGroupConfig();
    inited = true;
}

/** 解析 "0:" "1:" 这类盘符, 无效返回 -1 */
static int parse_volume(const TCHAR *mount) {
    if (mount == NULL || mount[0] < '0' || mount[0] > '9' || mount[1] != ':') {
        return -1;
    }
    const int vol = mount[0] - '0';
    return vol < FF_VOLUMES ? vol : -1;
}

/**
 * 挂载指定逻辑盘的 FatFs 文件系统
 * @param mount       盘符, 例如 "0:" "1:"
 * @param auto_format 没有文件系统时是否格式化 (会清除数据)
 *
 * - [fatFs_init]
 * - [fatFs_unmount]
 */
extern result_t fatFs_init(const TCHAR *mount, const bool auto_format) {
    const int vol = parse_volume(mount);
    if (vol < 0) {
        return Result_Err("无效的盘符");
    }

    system_init_once();

    FATFS *fs = &fs_list[vol];
    //在外部SPI Flash挂载文件系统，文件系统挂载时会对SPI设备初始化
    //初始化函数调用流程如下
    //f_mount()->find_volume()->disk_initialize->SPI_FLASH_Init()
    FRESULT res_flash = f_mount(fs, mount, 1); // 1 立即挂载；填 0 则推迟到第一次访问文件时

    //res_flash = FR_NO_FILESYSTEM;
    /*----------------------- 格式化测试 -----------------*/
    /* 如果没有文件系统就格式化创建创建文件系统 */
    if (res_flash == FR_NO_FILESYSTEM && auto_format) {
        //LOG_D("angcyo", "》FLASH还没有文件系统，即将进行格式化...");
        /* 格式化 */
        res_flash = f_mkfs(mount, 0, work, sizeof(work));

        if (res_flash == FR_OK) {
            //LOG_D("angcyo", "》FLASH已成功格式化文件系统。");
            /* 格式化后，先取消挂载 */
            res_flash = f_mount(NULL, mount, 1);
            /* 重新挂载*/
            res_flash = f_mount(fs, mount, 1);
            //LOG_D("angcyo", "》重新挂载结果：f_mount：%d", res_flash);
        } else {
            //LED1_ON;
            //LOG_E("angcyo", "《《格式化失败。》》f_mkfs:%d", res_flash);
            //while (1);
            return Result_Err("%s 格式化失败, f_mkfs:%d", mount, res_flash);
        }
    }
    if (res_flash != FR_OK) {
        //LOG_E("angcyo", "！！外部Flash挂载文件系统失败。(%d)", res_flash);
        //LOG_E("angcyo", "！！可能原因：SPI Flash初始化不成功。");
        //LOG_E("angcyo", "请下载 SPI—读写串行FLASH 例程测试，如果正常，在该例程f_mount语句下if语句前临时多添加一句 res_flash = FR_NO_FILESYSTEM; 让重新直接执行格式化流程");
        //while (1);
        return Result_Err("%s 外部Flash挂载文件系统失败。(%d)", mount, res_flash);
    } else {
        //LOG_D("angcyo", "》文件系统挂载成功，可以进行读写测试");
    }

    return Result_OK("%s 文件系统挂载成功", mount);
}

/** 卸载指定逻辑盘; 调用前应先关闭该盘上所有打开的文件和目录
 * - [fatFs_init]
 * - [fatFs_unmount]
 */
extern result_t fatFs_unmount(const TCHAR *mount) {
    if (parse_volume(mount) < 0) {
        return Result_Err("无效的盘符");
    }

    /* opt 必须为 0: 传 1 会在注销后尝试挂载, 返回 FR_NOT_ENABLED */
    const FRESULT res = f_mount(NULL, mount, 0);
    if (res != FR_OK) {
        return Result_Err("%s 卸载失败:%d", mount, res);
    }
    return Result_OK("%s 已卸载", mount);
}

/**
 * 拼接为 "盘符/路径", 例如 ("1:", "log/a.txt") -> "1:/log/a.txt"
 * path 开头的 '/' 可有可无; "" 或 "/" 表示根目录
 */
static bool make_path(char *out, const size_t size, const TCHAR *mount, const TCHAR *path) {
    if (parse_volume(mount) < 0 || path == NULL || strchr(path, ':') != NULL) {
        return false;
    }
    while (*path == '/') {
        path++;
    }
    const int n = snprintf(out, size, "%d:/%s", parse_volume(mount), path);
    return n >= 0 && (size_t) n < size;
}

/** 遍历 path_buf 指向的目录, 每一项都把完整路径交给回调 */
static FRESULT list_dir(const bool recursive, const fatfs_list_cb_t cb, void *ctx) {
    DIR dir;
    const size_t len = strlen(full_path);
    FRESULT res = f_opendir(&dir, full_path);
    if (res != FR_OK) {
        return res;
    }
    while ((res = f_readdir(&dir, &file_info)) == FR_OK && file_info.fname[0] != 0) {
        /* 先记下类型: 回调里调用其他接口可能覆盖 file_info */
        const bool is_dir = (file_info.fattrib & AM_DIR) != 0;
        const int n = snprintf(full_path + len, sizeof(full_path) - len, "%s%s",
                               full_path[len - 1] == '/' ? "" : "/", file_info.fname);
        if (n < 0 || (size_t) n >= sizeof(full_path) - len) {
            res = FR_INVALID_NAME; /* 路径过长 */
        } else {
            cb(full_path, &file_info, ctx);
            if (is_dir && recursive) {
                res = list_dir(recursive, cb, ctx);
            }
        }
        full_path[len] = '\0';
        if (res != FR_OK) {
            break;
        }
    }

    const FRESULT close_res = f_closedir(&dir);
    return res != FR_OK ? res : close_res;
}

extern result_t fatFs_list(const TCHAR *mount, const TCHAR *path, const bool recursive, const fatfs_list_cb_t cb,
                           void *ctx) {
    if (cb == NULL || !make_path(full_path, sizeof(full_path), mount, path)) {
        return Result_Err("参数无效");
    }

    const FRESULT res = list_dir(recursive, cb, ctx);
    if (res != FR_OK) {
        return Result_Err("%s 列出目录失败:%d", full_path, res);
    }
    return Result_OK("%s 列出目录完成", full_path);
}

extern result_t fatFs_create_file(const TCHAR *mount, const TCHAR *path, const void *data, const UINT len) {
    if (path == NULL) {
        return Result_Err("参数无效");
    }
    if (!make_path(full_path, sizeof(full_path), mount, path)) {
        return Result_Err("无效的盘符或路径");
    }

    /* FA_CREATE_NEW: 文件已存在时返回 FR_EXIST, 不覆盖 */
    /* FA_CREATE_ALWAYS: 文件已存在时覆盖 */
    FRESULT res = f_open(&file, full_path, FA_CREATE_NEW | FA_WRITE);
    if (res != FR_OK) {
        return Result_Err("%s 创建失败:%d", full_path, res);
    }
    /* 写入数据 */
    const bool write = data != NULL && len > 0;
    UINT written = 0;
    if (write) {
        res = f_write(&file, data, len, &written);
    } else {
        //写入空数据
        //res = f_write(&file, NULL, 0, &written);
    }

    /*  关闭文件 */
    const FRESULT close_res = f_close(&file);
    if (res == FR_OK) {
        res = close_res;
    }

    if (res != FR_OK || (write && written != len)) {
        f_unlink(full_path); /* 删除写了一半的文件 */
        return Result_Err("%s 写入失败:%d, %u/%u", full_path, res, written, len);
    }
    return Result_OK("%s 创建成功", full_path);
}

extern result_t fatFs_delete_file(const TCHAR *mount, const TCHAR *path) {
    if (path == NULL) {
        return Result_Err("参数无效");
    }
    if (!make_path(full_path, sizeof(full_path), mount, path)) {
        return Result_Err("无效的盘符或路径");
    }

    FRESULT res = f_stat(full_path, &file_info);
    if (res == FR_OK) {
        if (file_info.fattrib & AM_DIR) {
            return Result_Err("%s 是文件夹, 不是文件", full_path);
        }
        res = f_unlink(full_path);
    }

    if (res != FR_OK) {
        return Result_Err("%s 删除失败:%d", full_path, res);
    }
    return Result_OK("%s 删除成功", full_path);
}

extern result_t fatFs_read_file(const TCHAR *mount, const TCHAR *path, void *buf, const UINT size, UINT *read_len) {
    if (path == NULL || buf == NULL || read_len == NULL) {
        return Result_Err("参数无效");
    }
    if (!make_path(full_path, sizeof(full_path), mount, path)) {
        return Result_Err("无效的盘符或路径");
    }
    *read_len = 0;

    FRESULT res = f_open(&file, full_path, FA_READ);
    if (res != FR_OK) {
        return Result_Err("%s 打开失败:%d", full_path, res);
    }

    res = f_read(&file, buf, size, read_len);
    const FRESULT close_res = f_close(&file);
    if (res == FR_OK) {
        res = close_res;
    }

    if (res != FR_OK) {
        return Result_Err("%s 读取失败:%d", full_path, res);
    }
    return Result_OK("%s 读取成功", full_path);
}

extern result_t fatFs_foreach(const TCHAR *mount, const TCHAR *path, const fatfs_item_cb_t cb, const void *ctx) {
    DIR dir;
    if (cb == NULL || !make_path(full_path, sizeof(full_path), mount, path)) {
        return Result_Err("参数无效");
    }
    FRESULT res = f_opendir(&dir, full_path);
    if (res == FR_OK) {
        while ((res = f_readdir(&dir, &file_info)) == FR_OK && file_info.fname[0]) {
            cb(&file_info, ctx);
        }
        f_closedir(&dir);
    }
    return res == FR_OK ? Result_OK("完成") : Result_Err("列目录失败:%d", res);
}

/** 逐级创建文件夹, 已存在视为成功 */
extern result_t fatFs_mkdir(const TCHAR *mount, const TCHAR *path) {
    if (!make_path(full_path, sizeof(full_path), mount, path)) {
        return Result_Err("无效的盘符或路径");
    }

    const char *p = full_path + 3; /* 跳过 "1:/" */
    while (*p != '\0') {
        char *slash = strchr(p, '/');
        if (slash == p) {
            /* 跳过连续的 '/' */
            p++;
            continue;
        }
        if (slash != NULL) {
            *slash = '\0'; /* 临时截断到当前这一级 */
        }

        FRESULT res = f_mkdir(full_path);
        if (res == FR_EXIST) {
            /* 同名的可能是文件 */
            res = f_stat(full_path, &file_info);
            if (res == FR_OK && !(file_info.fattrib & AM_DIR)) {
                res = FR_EXIST;
            }
        }
        if (res != FR_OK) {
            return Result_Err("%s 创建文件夹失败:%d", full_path, res);
        }

        if (slash == NULL) {
            break;
        }
        *slash = '/'; /* 恢复, 继续下一级 */
        p = slash + 1;
    }
    return Result_OK("%s 文件夹已就绪", full_path);
}

static void fatfs_collect_path(const TCHAR *path, const FILINFO *info, void *ctx) {
    path_list_t *list = ctx;
    list->total++;
    if (list->count < PATH_ITEM_MAX) {
        snprintf(list->paths[list->count], PATH_MAX, "%s", path);
        list->is_dir[list->count] = (info->fattrib & AM_DIR) != 0;
        list->count++;
    }
}

/**
 * 使用[fatFs_list]枚举目录下的文件和文件夹
 * @param mount 盘符, 例如 "0:"
 * @param path 盘内目录, 例如 "log"; "" 或 "/" 表示根目录
 * @param recursive 是否递归
 * @param list 枚举结果
 * @return 枚举结果
 */
extern result_t file_list(const TCHAR *mount, const TCHAR *path, const bool recursive, path_list_t *list) {
    list->count = list->total = 0;
    return fatFs_list(mount, path, recursive, fatfs_collect_path, list);
}

/**
 * 使用[fatFs_create_file]创建文件
 * @param mount     盘符, 例如 "0:"
 * @param path      盘内文件路径, 不带盘符
 * @param data      文件内容, 空表示不写入
 * @param len       文件长度
 * @return
 */
extern result_t file_create(const TCHAR *mount, const TCHAR *path, const void *data, const UINT len) {
    return fatFs_create_file(mount, path, data, len);
}

/**
 * 创建文件夹, 支持多级, 已存在则不创建
 * @param mount     盘符, 例如 "0:"
 * @param path      盘内文件夹路径, 不带盘符
 * @return
 */
extern result_t dir_create(const TCHAR *mount, const TCHAR *path) {
    return fatFs_mkdir(mount, path);
}

/** 删除 full_path 指向目录里的全部内容 (不删除该目录本身) */
static FRESULT remove_contents(void) {
    DIR dir;
    const size_t len = strlen(full_path);
    FRESULT res = f_opendir(&dir, full_path);
    if (res != FR_OK) {
        return res;
    }

    while ((res = f_readdir(&dir, &file_info)) == FR_OK && file_info.fname[0] != 0) {
        const bool is_dir = (file_info.fattrib & AM_DIR) != 0;
        const int n = snprintf(full_path + len, sizeof(full_path) - len, "%s%s",
                               full_path[len - 1] == '/' ? "" : "/", file_info.fname);
        if (n < 0 || (size_t) n >= sizeof(full_path) - len) {
            res = FR_INVALID_NAME; /* 路径过长, 绝不能删除截断后的路径 */
        } else {
            if (is_dir) {
                res = remove_contents(); /* 先清空子目录 */
            }
            if (res == FR_OK) {
                res = f_unlink(full_path);
            }
        }
        full_path[len] = '\0';
        if (res != FR_OK) {
            break;
        }
    }

    const FRESULT close_res = f_closedir(&dir);
    return res != FR_OK ? res : close_res;
}

extern result_t fatFs_rmdir(const TCHAR *mount, const TCHAR *path) {
    if (!make_path(full_path, sizeof(full_path), mount, path)) {
        return Result_Err("无效的盘符或路径");
    }

    /* 去掉末尾的 '/', 根目录 "1:/" 保留 */
    size_t len = strlen(full_path);
    while (len > 3 && full_path[len - 1] == '/') {
        full_path[--len] = '\0';
    }

    FRESULT res = remove_contents();
    if (res == FR_OK && len > 3) {
        res = f_unlink(full_path); /* 根目录只清空, 不删除 */
    }

    if (res != FR_OK) {
        return Result_Err("%s 删除文件夹失败:%d", full_path, res);
    }
    return Result_OK("%s 删除完成", full_path);
}

/**
 * 删除文件夹及其全部内容, path 为根目录时清空整个盘
 */
extern result_t dir_delete(const TCHAR *mount, const TCHAR *path) {
    return fatFs_rmdir(mount, path);
}

/**
 * 获取文件系统容量
 * @param mount       盘符, 例如 "1:"
 * @param total_bytes 返回数据区总容量 (字节)
 * @param used_bytes  返回已用容量 (字节); 剩余 = total - used
 * @return
 */
extern result_t fatFs_get_space(const TCHAR *mount, uint64_t *total_bytes, uint64_t *used_bytes) {
    if (parse_volume(mount) < 0 || total_bytes == NULL || used_bytes == NULL) {
        return Result_Err("参数无效");
    }
    *total_bytes = *used_bytes = 0;

    DWORD free_clusters = 0;
    FATFS *fs = NULL;
    const FRESULT res = f_getfree(mount, &free_clusters, &fs);
    if (res != FR_OK) {
        return Result_Err("%s 获取容量失败:%d", mount, res);
    }

#if FF_MAX_SS != FF_MIN_SS
    const uint32_t sector_size = fs->ssize; /* 可变扇区大小 */
#else
    const uint32_t sector_size = FF_MAX_SS;
#endif
    const uint64_t cluster_size = (uint64_t) fs->csize * sector_size;

    /* n_fatent - 2 为数据区的总簇数 */
    *total_bytes = (uint64_t) (fs->n_fatent - 2) * cluster_size;
    *used_bytes = *total_bytes - (uint64_t) free_clusters * cluster_size;
    return Result_OK("%s 获取容量成功", mount);
}

/**
 * 从指定位置读取文件
 * read_len 小于 size 表示已到文件末尾
 *
 * - [file_read]
 * - [file_read_frames]
 */
extern result_t file_read(const TCHAR *mount, const TCHAR *path, const FSIZE_t offset, void *buf, const UINT size,
                          UINT *read_len) {
    if (buf == NULL || read_len == NULL) {
        return Result_Err("参数无效");
    }
    *read_len = 0;
    if (!make_path(full_path, sizeof(full_path), mount, path)) {
        return Result_Err("无效的盘符或路径");
    }

    FRESULT res = f_open(&file, full_path, FA_READ);
    if (res != FR_OK) {
        return Result_Err("%s 打开失败:%d", full_path, res);
    }

    res = f_lseek(&file, offset); /* 只读模式下超出文件大小会停在末尾 */
    if (res == FR_OK) {
        res = f_read(&file, buf, size, read_len);
    }

    const FRESULT close_res = f_close(&file);
    if (res == FR_OK) {
        res = close_res;
    }
    if (res != FR_OK) {
        return Result_Err("%s 读取失败:%d", full_path, res);
    }
    return Result_OK("%s 读取成功", full_path);
}

/**
 * 写文件, 文件不存在时创建
 * append 为 true 时追加到末尾, 否则覆盖原内容
 *
 * - [file_write]
 * - [file_write_frames]
 */
extern result_t file_write(const TCHAR *mount, const TCHAR *path, const void *data, const UINT len, const bool append) {
    if (data == NULL && len > 0) {
        return Result_Err("参数无效");
    }
    if (!make_path(full_path, sizeof(full_path), mount, path)) {
        return Result_Err("无效的盘符或路径");
    }

    const BYTE mode = (append ? FA_OPEN_APPEND : FA_CREATE_ALWAYS) | FA_WRITE;
    FRESULT res = f_open(&file, full_path, mode);
    if (res != FR_OK) {
        return Result_Err("%s 打开失败:%d", full_path, res);
    }

    UINT written = 0;
    if (len > 0) {
        res = f_write(&file, data, len, &written);
    }

    const FRESULT close_res = f_close(&file);
    if (res == FR_OK) {
        res = close_res;
    }
    if (res != FR_OK || written != len) {
        return Result_Err("%s 写入失败:%d, %u/%u", full_path, res, written, len);
    }
    return Result_OK("%s 写入成功", full_path);
}

extern result_t file_read_frames(const TCHAR *mount, const TCHAR *path, void *frame, const UINT frame_size,
                                 const file_read_frame_cb_t cb, void *ctx) {
    if (frame == NULL || frame_size == 0 || cb == NULL) {
        return Result_Err("参数无效");
    }
    if (!make_path(full_path, sizeof(full_path), mount, path)) {
        return Result_Err("无效的盘符或路径");
    }

    FRESULT res = f_open(&file, full_path, FA_READ);
    if (res != FR_OK) {
        return Result_Err("%s 打开失败:%d", full_path, res);
    }

    bool aborted = false;
    FSIZE_t offset = 0;
    UINT len = 0;
    do {
        res = f_read(&file, frame, frame_size, &len);
        if (res != FR_OK || len == 0) {
            break;
        }
        aborted = !cb(frame, len, offset, ctx);
        offset += len;
    } while (!aborted && len == frame_size); /* 不足一帧说明到了末尾 */

    const FRESULT close_res = f_close(&file);
    if (res == FR_OK) {
        res = close_res;
    }
    if (res != FR_OK) {
        return Result_Err("%s 读取失败:%d", full_path, res);
    }
    if (aborted) {
        return Result_Err("%s 读取被中止", full_path);
    }
    return Result_OK("%s 读取完成", full_path);
}

/** 分帧写文件, append 为 false 时覆盖。回调中不要调用本模块的其他接口
 * @param mount    盘符, 例如 "1:"
 * @param path     盘内文件路径, 不带盘符
 * @param frame    帧数据
 * @param frame_size 帧大小
 * @param cb       回调, 需要写入的一帧数据回调
 * @param ctx      调用方数据, 自定义的数据
 * @param append   true: 追加; false: 覆盖原内容
 *
 * - [file_write]
 * - [file_write_frames]
 */
extern result_t file_write_frames(const TCHAR *mount, const TCHAR *path, void *frame, const UINT frame_size,
                                  const file_write_frame_cb_t cb, void *ctx, const bool append) {
    if (frame == NULL || frame_size == 0 || cb == NULL) {
        return Result_Err("参数无效");
    }
    if (!make_path(full_path, sizeof(full_path), mount, path)) {
        return Result_Err("无效的盘符或路径");
    }

    const BYTE mode = (append ? FA_OPEN_APPEND : FA_CREATE_ALWAYS) | FA_WRITE;
    FRESULT res = f_open(&file, full_path, mode);
    if (res != FR_OK) {
        return Result_Err("%s 打开失败:%d", full_path, res);
    }

    bool aborted = false;
    FSIZE_t offset = 0; /* 本次调用已写入的字节数 */
    while (res == FR_OK) {
        const int len = cb(frame, frame_size, offset, ctx);
        if (len == 0) {
            break; /* 数据结束 */
        }
        if (len < 0 || (UINT) len > frame_size) {
            aborted = true;
            break;
        }
        UINT written = 0;
        res = f_write(&file, frame, (UINT) len, &written);
        if (res == FR_OK && written != (UINT) len) {
            res = FR_DENIED; /* 空间不足 */
        }
        offset += written;
    }

    const FRESULT close_res = f_close(&file);
    if (res == FR_OK) {
        res = close_res;
    }
    if (res != FR_OK) {
        return Result_Err("%s 写入失败:%d", full_path, res);
    }
    if (aborted) {
        return Result_Err("%s 写入被中止", full_path);
    }
    return Result_OK("%s 写入完成", full_path);
}

/**
 * 删除文件, 不删除文件夹
 * @param mount 盘符, 例如 "1:"
 * @param path  盘内文件路径, 不带盘符
 */
extern result_t file_delete(const TCHAR *mount, const TCHAR *path) {
    return fatFs_delete_file(mount, path);
}
