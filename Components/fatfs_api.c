//
// Created by angcyo on 2026-12-30 周三.
//


#include "app.h"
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
static BYTE ReadBuffer[1024] = {0}; /* 读缓冲区 */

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
    } else if (res_flash != FR_OK) {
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
