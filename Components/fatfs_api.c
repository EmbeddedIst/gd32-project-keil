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

static FATFS fs; /* FatFs文件系统对象 */
static FRESULT res_flash; /* 文件操作结果 */
static BYTE work[FF_MAX_SS]; /* Work area (larger is better for processing time) */
static BYTE ReadBuffer[1024] = {0}; /* 读缓冲区 */

/** 初始化FatFs文件系统*/
extern result_t fatFs_init(void) {
    /*使能cache*/
    cache_enable();

    /* 嵌套向量中断控制器组选择 */
    /* 提示 NVIC_PriorityGroupConfig() 在整个工程只需要调用一次来配置优先级分组*/
    NVIC_PriorityGroupConfig();

    //在外部SPI Flash挂载文件系统，文件系统挂载时会对SPI设备初始化
    //初始化函数调用流程如下
    //f_mount()->find_volume()->disk_initialize->SPI_FLASH_Init()
    res_flash = f_mount(&fs, "1:", 1); // 1 立即挂载；填 0 则推迟到第一次访问文件时

    //	res_flash = FR_NO_FILESYSTEM;
    /*----------------------- 格式化测试 -----------------*/
    /* 如果没有文件系统就格式化创建创建文件系统 */
    if (res_flash == FR_NO_FILESYSTEM) {
        //LOG_D("angcyo", "》FLASH还没有文件系统，即将进行格式化...");
        /* 格式化 */
        res_flash = f_mkfs("1:", 0, work, sizeof(work));

        if (res_flash == FR_OK) {
            //LOG_D("angcyo", "》FLASH已成功格式化文件系统。");
            /* 格式化后，先取消挂载 */
            res_flash = f_mount(NULL, "1:", 1);
            /* 重新挂载	*/
            res_flash = f_mount(&fs, "1:", 1);
            //LOG_D("angcyo", "》重新挂载结果：f_mount：%d", res_flash);
        } else {
            //LED1_ON;
            //LOG_E("angcyo", "《《格式化失败。》》f_mkfs:%d", res_flash);
            //while (1);
            return Result_Err("《《格式化失败。》》f_mkfs:%d", res_flash);
        }
    } else if (res_flash != FR_OK) {
        //LOG_E("angcyo", "！！外部Flash挂载文件系统失败。(%d)", res_flash);
        //LOG_E("angcyo", "！！可能原因：SPI Flash初始化不成功。");
        //LOG_E("angcyo", "请下载 SPI—读写串行FLASH 例程测试，如果正常，在该例程f_mount语句下if语句前临时多添加一句 res_flash = FR_NO_FILESYSTEM; 让重新直接执行格式化流程");
        //while (1);
        return Result_Err("！！外部Flash挂载文件系统失败。(%d)", res_flash);
    } else {
        //LOG_D("angcyo", "》文件系统挂载成功，可以进行读写测试");
    }

    return Result_OK("》文件系统挂载成功，可以进行读写测试");
}
