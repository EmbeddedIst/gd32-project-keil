//
// Created by angcyo on 2026-12-30 周三.
//

#ifndef FATFS_API_H
#define FATFS_API_H

#include <stdint.h>

#include "ff.h"
#include "util_api.h"

/* Number of volumes (logical drives) to be used. (1-10) */
#define FF_VOLUMES      2
#ifndef FF_VOLUMES
#endif

/* This set of options configures the range of sector size to be supported. (512,
/  1024, 2048 or 4096) Always set both 512 for most systems, generic memory card and
/  harddisk, but a larger value may be required for on-board flash memory and some
/  type of optical media. When FF_MAX_SS is larger than FF_MIN_SS, FatFs is configured
/  for variable sector size mode and disk_ioctl() function needs to implement
/  GET_SECTOR_SIZE command. */
#ifndef FF_MIN_SS
#define FF_MIN_SS       512
#endif
#ifndef FF_MAX_SS
#define FF_MAX_SS       4096
#endif

#define FA_OPEN_APPEND      0x30

#if _LFN_UNICODE
#define FF_T_(x)  u##x          /* "abc" -> u"abc" */
#else
#define FF_T_(x)  x
#endif
#define FF_T(x)   FF_T_(x)      /* 多一层，让参数里的宏先展开 */

//--

static FATFS fs_list[FF_VOLUMES]; /* 每个逻辑盘一个文件系统对象 */
static BYTE work[FF_MAX_SS]; /* f_mkfs 工作区, 各盘共用 (不可并发调用) */
static FIL file; /* 文件对象 (可能含扇区缓冲, 不放栈上) */
static FILINFO file_info; /* 目录项信息 */
static char full_path[256]; /* mount + path 拼接结果 */

#ifndef PATH_ITEM_MAX
#define PATH_ITEM_MAX            32  /* 最多返回路径数 */
#endif

#ifndef PATH_MAX
#define PATH_MAX                 256 /* 最大路径长度 */
#endif

typedef struct {
    TCHAR paths[PATH_ITEM_MAX][PATH_MAX]; // 按实际需要调整 // 约 8KB，不要放在栈上
    bool is_dir[PATH_ITEM_MAX]; // is_dir[i] 对应 paths[i]
    int count;
    int total; // total > count 说明数组装不下
} path_list_t;

/**
 * 挂载指定逻辑盘的 FatFs 文件系统
 * @param mount       盘符, 例如 "0:" "1:"
 * @param auto_format 没有文件系统时是否格式化 (会清除数据)
 */
extern result_t fatFs_init(const TCHAR *mount, bool auto_format);

/**
 * 卸载指定逻辑盘, 之后需重新 [fatFs_init] 才能访问
 * @param mount 盘符, 例如 "1:"
 */
extern result_t fatFs_unmount(const TCHAR *mount);

/**
 * 列表项回调
 * @param path  路径, 非完整路径, 例如 "/log/a.txt"; 仅在回调期间有效, 需要保存请复制
 * @param info      名称、大小、属性 (info->fattrib & AM_DIR 表示文件夹)
 * @param ctx       调用 fatFs_list 时传入的指针
 */
typedef void (*fatfs_list_cb_t)(const TCHAR *path, const FILINFO *info, void *ctx);

/**
 * 列出目录下的文件和文件夹
 * @param mount     盘符, 例如 "0:"
 * @param path      盘内目录, 例如 "log"; "" 或 "/" 表示根目录
 * @param recursive 是否包含所有子目录
 * @param cb        每一项调用一次; 回调中不要调用 fatFs_list / fatFs_foreach, 不要增删改名
 * @param ctx       调用 fatFs_list 时传入的指针
 */
extern result_t fatFs_list(const TCHAR *mount, const TCHAR *path, bool recursive, fatfs_list_cb_t cb, void *ctx);

/** 创建文件并写入内容, 文件已存在时失败; len 为 0 时创建空文件
 * @param mount     盘符, 例如 "0:"
 * @param path      盘内文件路径, 不带盘符
 * @param data      文件内容, 空表示不写入
 * @param len       文件长度
 */
extern result_t fatFs_create_file(const TCHAR *mount, const TCHAR *path, const void *data, UINT len);

/** 删除文件 (不删除文件夹) */
extern result_t fatFs_delete_file(const TCHAR *mount, const TCHAR *path);

/**
 * 从文件开头读取, 最多 size 字节
 * @param mount 盘符, 例如 "0:"
 * @param path 盘内文件路径, 不带盘符
 * @param buf 读取数据的缓冲区
 * @param size 缓冲区大小
 * @param read_len 返回实际读取的字节数; 不会自动补 '\0'
 */
extern result_t fatFs_read_file(const TCHAR *mount, const TCHAR *path, void *buf, UINT size, UINT *read_len);

typedef void (*fatfs_item_cb_t)(const FILINFO *info, const void *ctx);

extern result_t fatFs_foreach(const TCHAR *mount, const TCHAR *path, fatfs_item_cb_t cb, const void *ctx);

/** 逐级创建文件夹, 已存在视为成功 */
extern result_t fatFs_mkdir(const TCHAR *mount, const TCHAR *path);

/**
 * 使用[fatFs_list]枚举目录下的文件和文件夹
 * @param mount 盘符, 例如 "0:"
 * @param path 盘内目录, 例如 "log"; "" 或 "/" 表示根目录
 * @param recursive 是否递归
 * @param list 枚举结果
 * @return 枚举结果
 */
extern result_t file_list(const TCHAR *mount, const TCHAR *path, bool recursive, path_list_t *list);

/**
 * 使用[fatFs_create_file]创建文件
 * @param mount     盘符, 例如 "0:"
 * @param path      盘内文件路径, 不带盘符
 * @param data      文件内容, 空表示不写入
 * @param len       文件长度
 * @return
 */
extern result_t file_create(const TCHAR *mount, const TCHAR *path, const void *data, UINT len);

/**
 * 创建文件夹, 支持多级, 已存在则不创建
 * @param mount     盘符, 例如 "0:"
 * @param path      盘内文件夹路径, 不带盘符
 * @return
 */
extern result_t dir_create(const TCHAR *mount, const TCHAR *path);

/**
 * 递归删除文件夹及其全部内容
 * @param mount 盘符, 例如 "1:"
 * @param path  盘内文件夹路径; "" 或 "/" 表示清空整个盘 (不可恢复)
 */
extern result_t fatFs_rmdir(const TCHAR *mount, const TCHAR *path);

/** 同 [fatFs_rmdir] */
extern result_t dir_delete(const TCHAR *mount, const TCHAR *path);

/**
 * 获取文件系统容量
 * @param mount       盘符, 例如 "1:"
 * @param total_bytes 返回数据区总容量 (字节)
 * @param used_bytes  返回已用容量 (字节); 剩余 = total - used
 */
extern result_t fatFs_get_space(const TCHAR *mount, uint64_t *total_bytes, uint64_t *used_bytes);

/**
 * 从指定位置读取文件
 * @param mount    盘符, 例如 "1:"
 * @param path     盘内文件路径, 不带盘符
 * @param offset   起始位置 (字节), 0 表示从头
 * @param buf      缓冲区
 * @param size     最多读取字节数
 * @param read_len 实际读取字节数; 不会自动补 '\0'
 */
extern result_t file_read(const TCHAR *mount, const TCHAR *path, UINT offset,
                          void *buf, UINT size, UINT *read_len);

/**
 * 写文件, 文件不存在时创建 (父目录必须已存在)
 * @param mount  盘符, 例如 "1:"
 * @param path   盘内文件路径, 不带盘符
 * @param data   数据
 * @param len    数据长度
 * @param append true: 追加; false: 覆盖原内容
 */
extern result_t file_write(const TCHAR *mount, const TCHAR *path, const void *data, UINT len, bool append);

/**
 * 读到一帧时回调
 * @param data   帧数据
 * @param len    本帧长度, 最后一帧可能小于 frame_size
 * @param offset 本帧在文件中的位置
 * @param ctx    调用方数据
 * @return true 继续, false 中止
 */
typedef bool (*file_read_frame_cb_t)(const void *data, UINT len, UINT offset, void *ctx);

/**
 * 需要一帧数据时回调, 往 buf 里填数据
 * @param buf    缓冲区
 * @param size   buf 大小
 * @param offset 本次调用已写入的字节数
 * @param ctx    调用方数据, 自定义的数据
 * @return 填入的字节数; 0 表示结束; 负数表示中止
 */
typedef int (*file_write_frame_cb_t)(void *buf, UINT size, UINT offset, void *ctx);

/** 分帧读取整个文件。回调中不要调用本模块的其他接口
 * @param mount    盘符, 例如 "1:"
 * @param path     盘内文件路径, 不带盘符
 * @param frame    帧数据
 * @param frame_size 帧大小
 * @param cb       回调, 读到的数据回调
 * @param ctx      调用方数据, 自定义的数据
 */
extern result_t file_read_frames(const TCHAR *mount, const TCHAR *path, void *frame, UINT frame_size,
                                 file_read_frame_cb_t cb, void *ctx);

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
extern result_t file_write_frames(const TCHAR *mount, const TCHAR *path, void *frame, UINT frame_size,
                                  file_write_frame_cb_t cb, void *ctx, bool append);

/**
 * 删除文件, 不删除文件夹
 * @param mount 盘符, 例如 "1:"
 * @param path  盘内文件路径, 不带盘符
 */
extern result_t file_delete(const TCHAR *mount, const TCHAR *path);
#endif //FATFS_API_H
