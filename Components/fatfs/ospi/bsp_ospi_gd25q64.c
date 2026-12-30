/**
  ******************************************************************************
  * @file     bsp_ospi_gd25q64.c
  * @author   embedfire
  * @version  V1.1
  * @date     2025
  * @brief    flash gd25q64xx应用函数接口
  ******************************************************************************
  * @attention
  *
  * 实验平台：野火 GDH759IMK6-GD32开发板 
  * 论坛      ：http://www.firebbs.cn
  * 官网      ：https://embedfire.com/
  * 淘宝      ：https://yehuosm.tmall.com/
  *
  ******************************************************************************
  */ 
#include "gd32h7xx.h"
#include "bsp_ospi_gd25q64.h"
#include "bsp_ospi.h"


ospi_parameter_struct ospi_struct = {0};

/*!
    \brief      读flash id(单线)
    \param[in]  ospi_periph		: OSPIx(x=0,1)
    \param[in]  ospi_struct		: OSPI参数初始化结构的成员和成员值如下所示:
                prescaler		: between 0 and 255
                fifo_threshold	: OSPI_FIFO_THRESHOLD_x (x = 1, 2, ..., 31, 32)
                sample_shift	: OSPI_SAMPLE_SHIFTING_NONE, OSPI_SAMPLE_SHIFTING_HALF_CYCLE
                device_size		: OSPI_MESZ_x_BYTES (x = 2, 4, 8, ..., 512, 1024)
                                  OSPI_MESZ_x_KBS (x = 2, 4, 8, ..., 512, 1024)
                                  OSPI_MESZ_x_MBS (x = 2, 4, 8, ..., 2048, 4096)
                cs_hightime		: OSPI_CS_HIGH_TIME_x_CYCLE (x = 1, 2, ..., 63, 64)
                memory_type		: OSPI_MICRON_MODE, OSPI_MACRONIX_MODE, OSPI_STANDARD_MODE
								  OSPI_MACRONIX_RAM_MODE,
                wrap_size		: OSPI_DIRECT, OSPI_WRAP_16BYTES, OSPI_WRAP_32BYTES
								  OSPI_WRAP_64BYTES, OSPI_WRAP_128BYTES
                delay_hold_cycle: OSPI_DELAY_HOLD_NONE, OSPI_DELAY_HOLD_QUARTER_CYCLE
    \retval     none
*/
uint32_t OSPI_FLASH_READ_ID(uint32_t ospi_periph, ospi_parameter_struct *ospi_struct)
{
    uint8_t temp_id[4];
    ospi_regular_cmd_struct cmd_struct = {0};

    /* initialize read ID command */
    cmd_struct.ins_mode = OSPI_INSTRUCTION_1_LINE;//指定指令模式
    cmd_struct.addr_mode = OSPI_ADDRESS_NONE;//地址模式
    cmd_struct.data_mode = OSPI_DATA_1_LINE;//数据模式
    cmd_struct.dummy_cycles = OSPI_DUMYC_CYCLES_0;//数据阶段之前插入的空指令周期数

    cmd_struct.operation_type = OSPI_OPTYPE_COMMON_CFG;//指定配置是应用于常规寄存器还是写入操作的寄存器
    cmd_struct.instruction = GD25Q64CSIGR_READ_ID_CMD;//要发送的指令
    cmd_struct.ins_size = OSPI_INSTRUCTION_8_BITS;//指定指令大小
    cmd_struct.addr_size = OSPI_ADDRESS_24_BITS;//地址大小
    cmd_struct.addr_dtr_mode = OSPI_ADDRDTR_MODE_DISABLE;//地址阶段是否使能DTR模式
    cmd_struct.alter_bytes_mode = OSPI_ALTERNATE_BYTES_NONE;//交替字节模式
    cmd_struct.alter_bytes_size = OSPI_ALTERNATE_BYTES_32_BITS;//交替字节大小
    cmd_struct.alter_bytes_dtr_mode = OSPI_ABDTR_MODE_DISABLE;//交替字节阶段是否使能DTR模式
    cmd_struct.data_dtr_mode = OSPI_DADTR_MODE_DISABLE;//数据阶段是否使能DTR模式
    cmd_struct.nbdata = 3;                      /*传输的数据量*/

    /* send the command */
    ospi_command_config(ospi_periph, ospi_struct, &cmd_struct);

    /* receive data */
    ospi_receive(ospi_periph, temp_id);
    return (temp_id[0] << 16) | (temp_id[1] << 8) | temp_id[2] ;
}

/*!
    \brief      使能重置flash(单线)
    \param[in]  ospi_periph     : OSPIx(x=0,1)
    \param[in]  ospi_struct		: OSPI参数初始化结构的成员和成员值如下所示:
                prescaler		: between 0 and 255
                fifo_threshold	: OSPI_FIFO_THRESHOLD_x (x = 1, 2, ..., 31, 32)
                sample_shift	: OSPI_SAMPLE_SHIFTING_NONE, OSPI_SAMPLE_SHIFTING_HALF_CYCLE
                device_size		: OSPI_MESZ_x_BYTES (x = 2, 4, 8, ..., 512, 1024)
                                  OSPI_MESZ_x_KBS (x = 2, 4, 8, ..., 512, 1024)
                                  OSPI_MESZ_x_MBS (x = 2, 4, 8, ..., 2048, 4096)
                cs_hightime		: OSPI_CS_HIGH_TIME_x_CYCLE (x = 1, 2, ..., 63, 64)
                memory_type		: OSPI_MICRON_MODE, OSPI_MACRONIX_MODE, OSPI_STANDARD_MODE
								  OSPI_MACRONIX_RAM_MODE,
                wrap_size		: OSPI_DIRECT, OSPI_WRAP_16BYTES, OSPI_WRAP_32BYTES
								  OSPI_WRAP_64BYTES, OSPI_WRAP_128BYTES
                delay_hold_cycle: OSPI_DELAY_HOLD_NONE, OSPI_DELAY_HOLD_QUARTER_CYCLE
    \retval     none
*/
void OSPI_FLASH_RESET_ENABLE(uint32_t ospi_periph, ospi_parameter_struct *ospi_struct)
{
    ospi_regular_cmd_struct cmd_struct = {0};

    /* 初始化使能 flash 重新设置命令 */
    cmd_struct.ins_mode = OSPI_INSTRUCTION_1_LINE;
    cmd_struct.operation_type = OSPI_OPTYPE_COMMON_CFG;
    cmd_struct.instruction = GD25Q64CSIGR_RESET_ENABLE_CMD;
    cmd_struct.ins_size = OSPI_INSTRUCTION_8_BITS;
    cmd_struct.addr_mode = OSPI_ADDRESS_NONE;
    cmd_struct.addr_size = OSPI_ADDRESS_24_BITS;
    cmd_struct.addr_dtr_mode = OSPI_ADDRDTR_MODE_DISABLE;
    cmd_struct.alter_bytes_mode = OSPI_ALTERNATE_BYTES_NONE;
    cmd_struct.alter_bytes_size = OSPI_ALTERNATE_BYTES_32_BITS;
    cmd_struct.alter_bytes_dtr_mode = OSPI_ABDTR_MODE_DISABLE;
    cmd_struct.data_mode = OSPI_DATA_NONE;
    cmd_struct.data_dtr_mode = OSPI_DADTR_MODE_DISABLE;
    cmd_struct.dummy_cycles = OSPI_DUMYC_CYCLES_0;
    cmd_struct.nbdata = 0;

    /* 发送命令 */
    ospi_command_config(ospi_periph, ospi_struct, &cmd_struct);
}

/*!
    \brief      重置flash(单线)
    \param[in]  ospi_periph     : OSPIx(x=0,1)
    \param[in]  ospi_struct		: OSPI参数初始化结构的成员和成员值如下所示:
                prescaler		: between 0 and 255
                fifo_threshold	: OSPI_FIFO_THRESHOLD_x (x = 1, 2, ..., 31, 32)
                sample_shift	: OSPI_SAMPLE_SHIFTING_NONE, OSPI_SAMPLE_SHIFTING_HALF_CYCLE
                device_size		: OSPI_MESZ_x_BYTES (x = 2, 4, 8, ..., 512, 1024)
                                  OSPI_MESZ_x_KBS (x = 2, 4, 8, ..., 512, 1024)
                                  OSPI_MESZ_x_MBS (x = 2, 4, 8, ..., 2048, 4096)
                cs_hightime		: OSPI_CS_HIGH_TIME_x_CYCLE (x = 1, 2, ..., 63, 64)
                memory_type		: OSPI_MICRON_MODE, OSPI_MACRONIX_MODE, OSPI_STANDARD_MODE
								  OSPI_MACRONIX_RAM_MODE,
                wrap_size		: OSPI_DIRECT, OSPI_WRAP_16BYTES, OSPI_WRAP_32BYTES
								  OSPI_WRAP_64BYTES, OSPI_WRAP_128BYTES
                delay_hold_cycle: OSPI_DELAY_HOLD_NONE, OSPI_DELAY_HOLD_QUARTER_CYCLE
    \retval     none
*/
void OSPI_FLASH_RESET_MEMORY(uint32_t ospi_periph, ospi_parameter_struct *ospi_struct)
{
    ospi_regular_cmd_struct cmd_struct = {0};

    /* 初始化flash复位命令 */
    cmd_struct.ins_mode = OSPI_INSTRUCTION_1_LINE;
    cmd_struct.operation_type = OSPI_OPTYPE_COMMON_CFG;
    cmd_struct.instruction = GD25Q64CSIGR_RESET_MEMORY_CMD;
    cmd_struct.ins_size = OSPI_INSTRUCTION_8_BITS;
    cmd_struct.addr_mode = OSPI_ADDRESS_NONE;
    cmd_struct.addr_size = OSPI_ADDRESS_24_BITS;
    cmd_struct.addr_dtr_mode = OSPI_ADDRDTR_MODE_DISABLE;
    cmd_struct.alter_bytes_mode = OSPI_ALTERNATE_BYTES_NONE;
    cmd_struct.alter_bytes_size = OSPI_ALTERNATE_BYTES_32_BITS;
    cmd_struct.alter_bytes_dtr_mode = OSPI_ABDTR_MODE_DISABLE;
    cmd_struct.data_mode = OSPI_DATA_NONE;
    cmd_struct.data_dtr_mode = OSPI_DADTR_MODE_DISABLE;
    cmd_struct.dummy_cycles = OSPI_DUMYC_CYCLES_0;
    cmd_struct.nbdata = 0;

    /* 发送命令 */
    ospi_command_config(ospi_periph, ospi_struct, &cmd_struct);
}

/*!
    \brief      向FLASH发送 写使能 命令(单线)
    \param[in]  ospi_periph     : OSPIx(x=0,1)
    \param[in]  ospi_struct		: OSPI参数初始化结构的成员和成员值如下所示:
                prescaler		: between 0 and 255
                fifo_threshold	: OSPI_FIFO_THRESHOLD_x (x = 1, 2, ..., 31, 32)
                sample_shift	: OSPI_SAMPLE_SHIFTING_NONE, OSPI_SAMPLE_SHIFTING_HALF_CYCLE
                device_size		: OSPI_MESZ_x_BYTES (x = 2, 4, 8, ..., 512, 1024)
                                  OSPI_MESZ_x_KBS (x = 2, 4, 8, ..., 512, 1024)
                                  OSPI_MESZ_x_MBS (x = 2, 4, 8, ..., 2048, 4096)
                cs_hightime		: OSPI_CS_HIGH_TIME_x_CYCLE (x = 1, 2, ..., 63, 64)
                memory_type		: OSPI_MICRON_MODE, OSPI_MACRONIX_MODE, OSPI_STANDARD_MODE
								  OSPI_MACRONIX_RAM_MODE,
                wrap_size		: OSPI_DIRECT, OSPI_WRAP_16BYTES, OSPI_WRAP_32BYTES
								  OSPI_WRAP_64BYTES, OSPI_WRAP_128BYTES
                delay_hold_cycle: OSPI_DELAY_HOLD_NONE, OSPI_DELAY_HOLD_QUARTER_CYCLE
    \retval     none
*/
void OSPI_FLASH_WRITE_ENBALE(uint32_t ospi_periph, ospi_parameter_struct *ospi_struct)
{
    ospi_autopolling_struct autopl_cfg_struct = {0};
    ospi_regular_cmd_struct cmd_struct = {0};

    /* 初始化写使能命令 */
    cmd_struct.ins_mode = OSPI_INSTRUCTION_1_LINE;
    cmd_struct.operation_type = OSPI_OPTYPE_COMMON_CFG;
    cmd_struct.instruction = GD25Q64CSIGR_WRITE_ENABLE_CMD;
    cmd_struct.ins_size = OSPI_INSTRUCTION_8_BITS;
    cmd_struct.addr_mode = OSPI_ADDRESS_NONE;
    cmd_struct.addr_size = OSPI_ADDRESS_24_BITS;
    cmd_struct.addr_dtr_mode = OSPI_ADDRDTR_MODE_DISABLE;
    cmd_struct.alter_bytes_mode = OSPI_ALTERNATE_BYTES_NONE;
    cmd_struct.alter_bytes_size = OSPI_ALTERNATE_BYTES_32_BITS;
    cmd_struct.alter_bytes_dtr_mode = OSPI_ABDTR_MODE_DISABLE;
    cmd_struct.data_mode = OSPI_DATA_NONE;
    cmd_struct.data_dtr_mode = OSPI_DADTR_MODE_DISABLE;
    cmd_struct.dummy_cycles = OSPI_DUMYC_CYCLES_0;
    cmd_struct.nbdata = 0;

    /* 发送命令 */
    ospi_command_config(ospi_periph, ospi_struct, &cmd_struct);

    /* 配置自动轮询模式为等待写使能 */

    cmd_struct.data_mode = OSPI_DATA_1_LINE;
    cmd_struct.dummy_cycles = OSPI_DUMYC_CYCLES_0;
    
    cmd_struct.instruction = GD25Q64CSIGR_READ_STATUS_REG_CMD;
    cmd_struct.addr_dtr_mode = OSPI_ADDRDTR_MODE_DISABLE;
    cmd_struct.nbdata = 1;

    /* 发送命令 */
    ospi_command_config(ospi_periph, ospi_struct, &cmd_struct);

    autopl_cfg_struct.match = 2U;
    autopl_cfg_struct.mask  = 2U;
    autopl_cfg_struct.match_mode = OSPI_MATCH_MODE_AND;
    autopl_cfg_struct.interval = GD25Q64CSIGR_AUTOPOLLING_INTERVAL_TIME;
    autopl_cfg_struct.automatic_stop = OSPI_AUTOMATIC_STOP_MATCH;
    ospi_autopolling_mode(ospi_periph, ospi_struct, &autopl_cfg_struct);
}

/*!
    \brief      等待WIP(BUSY)标志被置0，即等待到FLASH内部数据写入完毕(单线)
    \param[in]  ospi_periph     : OSPIx(x=0,1)
    \param[in]  ospi_struct		: OSPI参数初始化结构的成员和成员值如下所示:
                prescaler		: between 0 and 255
                fifo_threshold	: OSPI_FIFO_THRESHOLD_x (x = 1, 2, ..., 31, 32)
                sample_shift	: OSPI_SAMPLE_SHIFTING_NONE, OSPI_SAMPLE_SHIFTING_HALF_CYCLE
                device_size		: OSPI_MESZ_x_BYTES (x = 2, 4, 8, ..., 512, 1024)
                                  OSPI_MESZ_x_KBS (x = 2, 4, 8, ..., 512, 1024)
                                  OSPI_MESZ_x_MBS (x = 2, 4, 8, ..., 2048, 4096)
                cs_hightime		: OSPI_CS_HIGH_TIME_x_CYCLE (x = 1, 2, ..., 63, 64)
                memory_type		: OSPI_MICRON_MODE, OSPI_MACRONIX_MODE, OSPI_STANDARD_MODE
								  OSPI_MACRONIX_RAM_MODE,
                wrap_size		: OSPI_DIRECT, OSPI_WRAP_16BYTES, OSPI_WRAP_32BYTES
								  OSPI_WRAP_64BYTES, OSPI_WRAP_128BYTES
                delay_hold_cycle: OSPI_DELAY_HOLD_NONE, OSPI_DELAY_HOLD_QUARTER_CYCLE
    \retval     none
*/
void OSPI_FLASH_AUTOPOLLING_MEM_READY(uint32_t ospi_periph, ospi_parameter_struct *ospi_struct)
{
    ospi_autopolling_struct autopl_cfg_struct = {0};
    ospi_regular_cmd_struct cmd_struct = {0};

    /* 初始化读状态注册命令 */
    cmd_struct.ins_mode = OSPI_INSTRUCTION_1_LINE;
    cmd_struct.addr_mode = OSPI_ADDRESS_NONE;
    cmd_struct.data_mode = OSPI_DATA_1_LINE;
    cmd_struct.dummy_cycles = OSPI_DUMYC_CYCLES_0;

    cmd_struct.operation_type = OSPI_OPTYPE_COMMON_CFG;
    cmd_struct.ins_size = OSPI_INSTRUCTION_8_BITS;
    cmd_struct.instruction = GD25Q64CSIGR_READ_STATUS_REG_CMD;
    cmd_struct.addr_dtr_mode = OSPI_ADDRDTR_MODE_DISABLE;
    cmd_struct.addr_size = OSPI_ADDRESS_24_BITS;
    cmd_struct.address = 0U;
    cmd_struct.alter_bytes_mode = OSPI_ALTERNATE_BYTES_NONE;
    cmd_struct.alter_bytes_size = OSPI_ALTERNATE_BYTES_32_BITS;
    cmd_struct.alter_bytes_dtr_mode = OSPI_ABDTR_MODE_DISABLE;
    cmd_struct.data_dtr_mode = OSPI_DADTR_MODE_DISABLE;
    cmd_struct.nbdata = 1;

    /* 发送命令 */
    ospi_command_config(ospi_periph, ospi_struct, &cmd_struct);

    /* 配置OSPI自动轮询方式 */
    autopl_cfg_struct.match = 0U;
    autopl_cfg_struct.mask  = GD25Q64CSIGR_SR_WIP;
    autopl_cfg_struct.match_mode = OSPI_MATCH_MODE_AND;
    autopl_cfg_struct.interval = GD25Q64CSIGR_AUTOPOLLING_INTERVAL_TIME;
    autopl_cfg_struct.automatic_stop = OSPI_AUTOMATIC_STOP_MATCH;
    ospi_autopolling_mode(ospi_periph, ospi_struct, &autopl_cfg_struct);
}

/*!
    \brief      擦除指定的flash块函数(单线)
    \param[in]  ospi_periph     : OSPIx(x=0,1)
    \param[in]  ospi_struct		: OSPI参数初始化结构的成员和成员值如下所示:
                prescaler		: between 0 and 255
                fifo_threshold	: OSPI_FIFO_THRESHOLD_x (x = 1, 2, ..., 31, 32)
                sample_shift	: OSPI_SAMPLE_SHIFTING_NONE, OSPI_SAMPLE_SHIFTING_HALF_CYCLE
                device_size		: OSPI_MESZ_x_BYTES (x = 2, 4, 8, ..., 512, 1024)
                                  OSPI_MESZ_x_KBS (x = 2, 4, 8, ..., 512, 1024)
                                  OSPI_MESZ_x_MBS (x = 2, 4, 8, ..., 2048, 4096)
                cs_hightime		: OSPI_CS_HIGH_TIME_x_CYCLE (x = 1, 2, ..., 63, 64)
                memory_type		: OSPI_MICRON_MODE, OSPI_MACRONIX_MODE, OSPI_STANDARD_MODE
								  OSPI_MACRONIX_RAM_MODE,
                wrap_size		: OSPI_DIRECT, OSPI_WRAP_16BYTES, OSPI_WRAP_32BYTES
								  OSPI_WRAP_64BYTES, OSPI_WRAP_128BYTES
                delay_hold_cycle: OSPI_DELAY_HOLD_NONE, OSPI_DELAY_HOLD_QUARTER_CYCLE
    \param[in]  addr_size       : 地址的大小
    \param[in]  address         : 擦除地址
    \param[in]  block_size      : 要擦除的块大小
    \retval     none
*/
void OSPI_FLASH_BLOCK_ERASE(uint32_t ospi_periph, ospi_parameter_struct *ospi_struct, uint32_t addr, erase_size block_size)
{
    ospi_regular_cmd_struct cmd_struct = {0};

    /* 初始化块擦除命令 */
    cmd_struct.ins_mode = OSPI_INSTRUCTION_1_LINE;
    cmd_struct.addr_mode = OSPI_ADDRESS_1_LINE;

    if(GD25Q64CSIGR_ERASE_64K == block_size) 
    {
        cmd_struct.instruction = GD25Q64CSIGR_BLOCK_ERASE_64K_CMD;
    } 
    else 
    {
        cmd_struct.instruction = GD25Q64CSIGR_SECTOR_ERASE_4K_CMD;
    }
    cmd_struct.operation_type = OSPI_OPTYPE_COMMON_CFG;
    cmd_struct.ins_size = OSPI_INSTRUCTION_8_BITS;
    cmd_struct.addr_size = OSPI_ADDRESS_24_BITS;
    cmd_struct.address = addr;
    cmd_struct.alter_bytes_mode = OSPI_ALTERNATE_BYTES_NONE;
    cmd_struct.alter_bytes_size = OSPI_ALTERNATE_BYTES_32_BITS;
    cmd_struct.alter_bytes_dtr_mode = OSPI_ABDTR_MODE_DISABLE;
    cmd_struct.data_mode = OSPI_DATA_NONE;
    cmd_struct.data_dtr_mode = OSPI_DADTR_MODE_DISABLE;
    cmd_struct.dummy_cycles = OSPI_DUMYC_CYCLES_0;
    cmd_struct.nbdata = 0;

    /* 发送命令 */
    ospi_command_config(ospi_periph, ospi_struct, &cmd_struct);
}

/*!
    \brief      向flash写入数据，页内写入，数据不能大于256字节(单线)
    \param[in]  ospi_periph: OSPIx(x=0,1)
    \param[in]  ospi_struct: OSPI parameter initialization stuct members of the structure
                             and the member values are shown as below:
                  prescaler: between 0 and 255
                  fifo_threshold: OSPI_FIFO_THRESHOLD_x (x = 1, 2, ..., 31, 32)
                  sample_shift: OSPI_SAMPLE_SHIFTING_NONE, OSPI_SAMPLE_SHIFTING_HALF_CYCLE
                  device_size: OSPI_MESZ_x_BYTES (x = 2, 4, 8, ..., 512, 1024)
                             OSPI_MESZ_x_KBS (x = 2, 4, 8, ..., 512, 1024)
                             OSPI_MESZ_x_MBS (x = 2, 4, 8, ..., 2048, 4096)
                  cs_hightime: OSPI_CS_HIGH_TIME_x_CYCLE (x = 1, 2, ..., 63, 64)
                  memory_type: OSPI_MICRON_MODE, OSPI_MACRONIX_MODE, OSPI_STANDARD_MODE
                             OSPI_MACRONIX_RAM_MODE,
                  wrap_size: OSPI_DIRECT, OSPI_WRAP_16BYTES, OSPI_WRAP_32BYTES
                           OSPI_WRAP_64BYTES, OSPI_WRAP_128BYTES
                  delay_hold_cycle: OSPI_DELAY_HOLD_NONE, OSPI_DELAY_HOLD_QUARTER_CYCLE
    \param[in]  pdata: pointer to data to be written
    \param[in]  addr: write start address
    \param[in]  data_size: size of data to write
    \retval     none
*/
void OSPI_FLASH_PAGE_PROGRAM(uint32_t ospi_periph, ospi_parameter_struct *ospi_struct, uint8_t *pdata,
                             uint32_t addr, uint32_t data_size)
{
    ospi_regular_cmd_struct cmd_struct = {0};

    /* 初始化页编程命令 */
    cmd_struct.ins_mode = OSPI_INSTRUCTION_1_LINE;
    cmd_struct.addr_mode = OSPI_ADDRESS_1_LINE;
    cmd_struct.data_mode = OSPI_DATA_1_LINE;

    cmd_struct.instruction = GD25Q64CSIGR_PAGE_PROG_CMD;
    cmd_struct.addr_size = OSPI_ADDRESS_24_BITS;

    cmd_struct.operation_type = OSPI_OPTYPE_COMMON_CFG;
    cmd_struct.ins_size = OSPI_INSTRUCTION_8_BITS;
    cmd_struct.addr_dtr_mode = OSPI_ADDRDTR_MODE_DISABLE;
    cmd_struct.address = addr;
    cmd_struct.alter_bytes_mode = OSPI_ALTERNATE_BYTES_NONE;
    cmd_struct.alter_bytes_size = OSPI_ALTERNATE_BYTES_32_BITS;
    cmd_struct.alter_bytes_dtr_mode = OSPI_ABDTR_MODE_DISABLE;
    cmd_struct.data_dtr_mode = OSPI_DADTR_MODE_DISABLE;
    cmd_struct.nbdata = data_size;
    cmd_struct.dummy_cycles = OSPI_DUMYC_CYCLES_0;

    /* 发送命令 */
    ospi_command_config(ospi_periph, ospi_struct, &cmd_struct);
    /* 数据传输 */
    ospi_transmit(ospi_periph, pdata);
}

/*!
    \brief      从flash中读取数据(单线)
    \param[in]  ospi_periph: OSPIx(x=0,1)
    \param[in]  ospi_struct: OSPI parameter initialization stuct members of the structure
                             and the member values are shown as below:
                  prescaler: between 0 and 255
                  fifo_threshold: OSPI_FIFO_THRESHOLD_x (x = 1, 2, ..., 31, 32)
                  sample_shift: OSPI_SAMPLE_SHIFTING_NONE, OSPI_SAMPLE_SHIFTING_HALF_CYCLE
                  device_size: OSPI_MESZ_x_BYTES (x = 2, 4, 8, ..., 512, 1024)
                             OSPI_MESZ_x_KBS (x = 2, 4, 8, ..., 512, 1024)
                             OSPI_MESZ_x_MBS (x = 2, 4, 8, ..., 2048, 4096)
                  cs_hightime: OSPI_CS_HIGH_TIME_x_CYCLE (x = 1, 2, ..., 63, 64)
                  memory_type: OSPI_MICRON_MODE, OSPI_MACRONIX_MODE, OSPI_STANDARD_MODE
                             OSPI_MACRONIX_RAM_MODE,
                  wrap_size: OSPI_DIRECT, OSPI_WRAP_16BYTES, OSPI_WRAP_32BYTES
                           OSPI_WRAP_64BYTES, OSPI_WRAP_128BYTES
                  delay_hold_cycle: OSPI_DELAY_HOLD_NONE, OSPI_DELAY_HOLD_QUARTER_CYCLE
    \param[in]  pdata: pointer to data to be read
    \param[in]  addr: read start address
    \param[in]  data_size: size of data to read
    \retval     none
*/
void OSPI_FLASH_FAST_READ(uint32_t ospi_periph, ospi_parameter_struct *ospi_struct, uint8_t *pdata,
                          uint32_t addr, uint32_t data_size)
{
    ospi_regular_cmd_struct cmd_struct = {0};

    /* 初始化读命令 */
    cmd_struct.ins_mode = OSPI_INSTRUCTION_1_LINE;
    cmd_struct.addr_mode = OSPI_ADDRESS_1_LINE;
    cmd_struct.data_mode = OSPI_DATA_1_LINE;
    cmd_struct.dummy_cycles = OSPI_DUMYC_CYCLES_8;

    cmd_struct.instruction = GD25Q64CSIGR_FAST_READ_CMD;
    cmd_struct.addr_size = OSPI_ADDRESS_24_BITS;
    cmd_struct.operation_type = OSPI_OPTYPE_COMMON_CFG;
    cmd_struct.ins_size = OSPI_INSTRUCTION_8_BITS;
    cmd_struct.addr_dtr_mode = OSPI_ADDRDTR_MODE_DISABLE;
    cmd_struct.address = addr;
    cmd_struct.alter_bytes_mode = OSPI_ALTERNATE_BYTES_NONE;
    cmd_struct.alter_bytes_size = OSPI_ALTERNATE_BYTES_32_BITS;
    cmd_struct.alter_bytes_dtr_mode = OSPI_ABDTR_MODE_DISABLE;
    cmd_struct.data_dtr_mode = OSPI_DADTR_MODE_DISABLE;
    cmd_struct.nbdata = data_size;

    /* 发送命令 */
    ospi_command_config(ospi_periph, ospi_struct, &cmd_struct);

    /* 接收数据 */
    ospi_receive(ospi_periph, pdata);
}

/*!
    \brief      写闪存易失性配置寄存器(单线)
    \param[in]  ospi_periph: OSPIx(x=0,1)
    \param[in]  ospi_struct: OSPI parameter initialization stuct members of the structure
                             and the member values are shown as below:
                  prescaler: between 0 and 255
                  fifo_threshold: OSPI_FIFO_THRESHOLD_x (x = 1, 2, ..., 31, 32)
                  sample_shift: OSPI_SAMPLE_SHIFTING_NONE, OSPI_SAMPLE_SHIFTING_HALF_CYCLE
                  device_size: OSPI_MESZ_x_BYTES (x = 2, 4, 8, ..., 512, 1024)
                             OSPI_MESZ_x_KBS (x = 2, 4, 8, ..., 512, 1024)
                             OSPI_MESZ_x_MBS (x = 2, 4, 8, ..., 2048, 4096)
                  cs_hightime: OSPI_CS_HIGH_TIME_x_CYCLE (x = 1, 2, ..., 63, 64)
                  memory_type: OSPI_MICRON_MODE, OSPI_MACRONIX_MODE, OSPI_STANDARD_MODE
                             OSPI_MACRONIX_RAM_MODE,
                  wrap_size: OSPI_DIRECT, OSPI_WRAP_16BYTES, OSPI_WRAP_32BYTES
                           OSPI_WRAP_64BYTES, OSPI_WRAP_128BYTES
                  delay_hold_cycle: OSPI_DELAY_HOLD_NONE, OSPI_DELAY_HOLD_QUARTER_CYCLE
    \retval     none
*/
void OSPI_FLASH_WRITE_VOLATILECFG_REGISTER(uint32_t ospi_periph, ospi_parameter_struct *ospi_struct)
{
    ospi_regular_cmd_struct cmd_struct = {0};

    /* initialize write enable for volatile status register command */
    cmd_struct.ins_mode = OSPI_INSTRUCTION_1_LINE;

    cmd_struct.operation_type = OSPI_OPTYPE_COMMON_CFG;
    cmd_struct.instruction = GD25Q64CSIGR_WRITE_ENABLE_VOLATILE_STATUS_CFG_CMD;
    cmd_struct.ins_size = OSPI_INSTRUCTION_8_BITS;
    cmd_struct.addr_mode = OSPI_ADDRESS_NONE;
    cmd_struct.addr_size = OSPI_ADDRESS_24_BITS;
    cmd_struct.addr_dtr_mode = OSPI_ADDRDTR_MODE_DISABLE;
    cmd_struct.alter_bytes_mode = OSPI_ALTERNATE_BYTES_NONE;
    cmd_struct.alter_bytes_size = OSPI_ALTERNATE_BYTES_32_BITS;
    cmd_struct.alter_bytes_dtr_mode = OSPI_ABDTR_MODE_DISABLE;
    cmd_struct.data_mode = OSPI_DATA_NONE;
    cmd_struct.data_dtr_mode = OSPI_DADTR_MODE_DISABLE;
    cmd_struct.dummy_cycles = OSPI_DUMYC_CYCLES_0;
    cmd_struct.nbdata = 0;

    /* send the command */
    ospi_command_config(ospi_periph, ospi_struct, &cmd_struct);

}


 /**
  * @brief  对FLASH写入数据，调用本函数写入数据前需要先擦除扇区，可跨页写入(基于单线模式操作)
  * @param	pBuffer，要写入数据的指针
  * @param  WriteAddr，写入地址
  * @param  NumByteToWrite，写入数据长度
  * @retval 无
  */
void SPI_FLASH_BufferWrite(uint8_t* pBuffer, uint32_t WriteAddr, uint16_t NumByteToWrite)
{
  uint8_t NumOfPage = 0, NumOfSingle = 0, Addr = 0, count = 0, temp = 0;
	
	/*mod运算求余，若writeAddr是GD25Q64CSIGR_PAGE_SIZE整数倍，运算结果Addr值为0*/
  Addr = WriteAddr % GD25Q64CSIGR_PAGE_SIZE;
	
	/*差count个数据值，刚好可以对齐到页地址*/
  count = GD25Q64CSIGR_PAGE_SIZE - Addr;
	/*计算出要写多少整数页*/
  NumOfPage =  NumByteToWrite / GD25Q64CSIGR_PAGE_SIZE;
	/*mod运算求余，计算出剩余不满一页的字节数*/
  NumOfSingle = NumByteToWrite % GD25Q64CSIGR_PAGE_SIZE;
	
	/* Addr=0,则WriteAddr 刚好按页对齐 aligned  */
  if (Addr == 0)
  {
		/* NumByteToWrite < GD25Q64CSIGR_PAGE_SIZE */
    if (NumOfPage == 0) 
    {

        OSPI_FLASH_AUTOPOLLING_MEM_READY(OSPI_INTERFACE, &ospi_struct);
        OSPI_FLASH_WRITE_ENBALE(OSPI_INTERFACE, &ospi_struct);
        OSPI_FLASH_PAGE_PROGRAM(OSPI_INTERFACE, &ospi_struct, pBuffer, WriteAddr, NumByteToWrite);
        OSPI_FLASH_AUTOPOLLING_MEM_READY(OSPI_INTERFACE, &ospi_struct);
    }
    else /* NumByteToWrite > GD25Q64CSIGR_PAGE_SIZE */
    { 
			/*先把整数页都写了*/
      while (NumOfPage--)
      {
          OSPI_FLASH_AUTOPOLLING_MEM_READY(OSPI_INTERFACE, &ospi_struct);
          OSPI_FLASH_WRITE_ENBALE(OSPI_INTERFACE, &ospi_struct);
          OSPI_FLASH_PAGE_PROGRAM(OSPI_INTERFACE, &ospi_struct, pBuffer, WriteAddr, GD25Q64CSIGR_PAGE_SIZE);
          OSPI_FLASH_AUTOPOLLING_MEM_READY(OSPI_INTERFACE, &ospi_struct);
        WriteAddr +=  GD25Q64CSIGR_PAGE_SIZE;
        pBuffer += GD25Q64CSIGR_PAGE_SIZE;
      }
			/*若有多余的不满一页的数据，把它写完*/
        OSPI_FLASH_AUTOPOLLING_MEM_READY(OSPI_INTERFACE, &ospi_struct);
        OSPI_FLASH_WRITE_ENBALE(OSPI_INTERFACE, &ospi_struct);
        OSPI_FLASH_PAGE_PROGRAM(OSPI_INTERFACE, &ospi_struct, pBuffer, WriteAddr, NumOfSingle);
        OSPI_FLASH_AUTOPOLLING_MEM_READY(OSPI_INTERFACE, &ospi_struct);
    }
  }
	/* 若地址与 GD25Q64CSIGR_PAGE_SIZE 不对齐  */
  else 
  {
		/* NumByteToWrite < GD25Q64CSIGR_PAGE_SIZE */
    if (NumOfPage == 0)
    {
			/*当前页剩余的count个位置比NumOfSingle小，一页写不完*/
      if (NumOfSingle > count) 
      {
        temp = NumOfSingle - count;
				/*先写满当前页*/
          OSPI_FLASH_AUTOPOLLING_MEM_READY(OSPI_INTERFACE, &ospi_struct);
          OSPI_FLASH_WRITE_ENBALE(OSPI_INTERFACE, &ospi_struct);
          OSPI_FLASH_PAGE_PROGRAM(OSPI_INTERFACE, &ospi_struct, pBuffer, WriteAddr, count);
          OSPI_FLASH_AUTOPOLLING_MEM_READY(OSPI_INTERFACE, &ospi_struct);
				
        WriteAddr +=  count;
        pBuffer += count;
				/*再写剩余的数据*/
          OSPI_FLASH_AUTOPOLLING_MEM_READY(OSPI_INTERFACE, &ospi_struct);
          OSPI_FLASH_WRITE_ENBALE(OSPI_INTERFACE, &ospi_struct);
          OSPI_FLASH_PAGE_PROGRAM(OSPI_INTERFACE, &ospi_struct, pBuffer, WriteAddr, temp);
          OSPI_FLASH_AUTOPOLLING_MEM_READY(OSPI_INTERFACE, &ospi_struct);
      }
      else /*当前页剩余的count个位置能写完NumOfSingle个数据*/
      {
          OSPI_FLASH_AUTOPOLLING_MEM_READY(OSPI_INTERFACE, &ospi_struct);
          OSPI_FLASH_WRITE_ENBALE(OSPI_INTERFACE, &ospi_struct);
          OSPI_FLASH_PAGE_PROGRAM(OSPI_INTERFACE, &ospi_struct, pBuffer, WriteAddr, NumByteToWrite);
          OSPI_FLASH_AUTOPOLLING_MEM_READY(OSPI_INTERFACE, &ospi_struct);
      }
    }
    else /* NumByteToWrite > GD25Q64CSIGR_PAGE_SIZE */
    {
			/*地址不对齐多出的count分开处理，不加入这个运算*/
      NumByteToWrite -= count;
      NumOfPage =  NumByteToWrite / GD25Q64CSIGR_PAGE_SIZE;
      NumOfSingle = NumByteToWrite % GD25Q64CSIGR_PAGE_SIZE;
			
			/* 先写完count个数据，为的是让下一次要写的地址对齐 */
        OSPI_FLASH_AUTOPOLLING_MEM_READY(OSPI_INTERFACE, &ospi_struct);
        OSPI_FLASH_WRITE_ENBALE(OSPI_INTERFACE, &ospi_struct);
        OSPI_FLASH_PAGE_PROGRAM(OSPI_INTERFACE, &ospi_struct, pBuffer, WriteAddr, count);
        OSPI_FLASH_AUTOPOLLING_MEM_READY(OSPI_INTERFACE, &ospi_struct);
			
			/* 接下来就重复地址对齐的情况 */
      WriteAddr +=  count;
      pBuffer += count;
			/*把整数页都写了*/
      while (NumOfPage--)
      {
          OSPI_FLASH_AUTOPOLLING_MEM_READY(OSPI_INTERFACE, &ospi_struct);
          OSPI_FLASH_WRITE_ENBALE(OSPI_INTERFACE, &ospi_struct);
          OSPI_FLASH_PAGE_PROGRAM(OSPI_INTERFACE, &ospi_struct, pBuffer, WriteAddr, GD25Q64CSIGR_PAGE_SIZE);
          OSPI_FLASH_AUTOPOLLING_MEM_READY(OSPI_INTERFACE, &ospi_struct);
        WriteAddr +=  GD25Q64CSIGR_PAGE_SIZE;
        pBuffer += GD25Q64CSIGR_PAGE_SIZE;
      }
			/*若有多余的不满一页的数据，把它写完*/
      if (NumOfSingle != 0)
      {
          OSPI_FLASH_AUTOPOLLING_MEM_READY(OSPI_INTERFACE, &ospi_struct);
          OSPI_FLASH_WRITE_ENBALE(OSPI_INTERFACE, &ospi_struct);
          OSPI_FLASH_PAGE_PROGRAM(OSPI_INTERFACE, &ospi_struct, pBuffer, WriteAddr, NumOfSingle);
          OSPI_FLASH_AUTOPOLLING_MEM_READY(OSPI_INTERFACE, &ospi_struct);
      }
    }
  }
}

/*!
    \brief      读状态寄存器(单线)
    \param[in]  ospi_periph: OSPIx(x=0,1)
    \param[in]  ospi_struct: OSPI parameter initialization stuct members of the structure
                             and the member values are shown as below:
                  prescaler: between 0 and 255
                  fifo_threshold: OSPI_FIFO_THRESHOLD_x (x = 1, 2, ..., 31, 32)
                  sample_shift: OSPI_SAMPLE_SHIFTING_NONE, OSPI_SAMPLE_SHIFTING_HALF_CYCLE
                  device_size: OSPI_MESZ_x_BYTES (x = 2, 4, 8, ..., 512, 1024)
                             OSPI_MESZ_x_KBS (x = 2, 4, 8, ..., 512, 1024)
                             OSPI_MESZ_x_MBS (x = 2, 4, 8, ..., 2048, 4096)
                  cs_hightime: OSPI_CS_HIGH_TIME_x_CYCLE (x = 1, 2, ..., 63, 64)
                  memory_type: OSPI_MICRON_MODE, OSPI_MACRONIX_MODE, OSPI_STANDARD_MODE
                             OSPI_MACRONIX_RAM_MODE,
                  wrap_size: OSPI_DIRECT, OSPI_WRAP_16BYTES, OSPI_WRAP_32BYTES
                           OSPI_WRAP_64BYTES, OSPI_WRAP_128BYTES
                  delay_hold_cycle: OSPI_DELAY_HOLD_NONE, OSPI_DELAY_HOLD_QUARTER_CYCLE
    \param[in]  cmd: 读状态寄存器123的命令
    \retval     状态寄存器的值
*/
uint8_t OSPI_READ_STATUS_REGISTER(uint32_t ospi_periph, ospi_parameter_struct *ospi_struct, uint8_t cmd)
{
    uint8_t status;
    ospi_regular_cmd_struct cmd_struct = {0};
     
    /* 初始化读状态寄存器命令 */
    cmd_struct.ins_mode = OSPI_INSTRUCTION_1_LINE;
    cmd_struct.data_mode = OSPI_DATA_1_LINE;
    cmd_struct.dummy_cycles = OSPI_DUMYC_CYCLES_0;

    cmd_struct.operation_type = OSPI_OPTYPE_COMMON_CFG;
    cmd_struct.ins_size = OSPI_INSTRUCTION_8_BITS;
    cmd_struct.instruction = cmd;
    cmd_struct.addr_mode = OSPI_ADDRESS_NONE;
    cmd_struct.alter_bytes_mode = OSPI_ALTERNATE_BYTES_NONE;
    cmd_struct.data_dtr_mode = OSPI_DADTR_MODE_DISABLE;
    cmd_struct.nbdata = 1;
    
    /* send the command */
    ospi_command_config(ospi_periph, ospi_struct, &cmd_struct);
   
    /* reception of the data */
    ospi_receive(ospi_periph, &status);
    
    return status;
}

/*!
    \brief      写状态寄存器(单线)
    \param[in]  ospi_periph: OSPIx(x=0,1)
    \param[in]  ospi_struct: OSPI parameter initialization stuct members of the structure
                             and the member values are shown as below:
                  prescaler: between 0 and 255
                  fifo_threshold: OSPI_FIFO_THRESHOLD_x (x = 1, 2, ..., 31, 32)
                  sample_shift: OSPI_SAMPLE_SHIFTING_NONE, OSPI_SAMPLE_SHIFTING_HALF_CYCLE
                  device_size: OSPI_MESZ_x_BYTES (x = 2, 4, 8, ..., 512, 1024)
                             OSPI_MESZ_x_KBS (x = 2, 4, 8, ..., 512, 1024)
                             OSPI_MESZ_x_MBS (x = 2, 4, 8, ..., 2048, 4096)
                  cs_hightime: OSPI_CS_HIGH_TIME_x_CYCLE (x = 1, 2, ..., 63, 64)
                  memory_type: OSPI_MICRON_MODE, OSPI_MACRONIX_MODE, OSPI_STANDARD_MODE
                             OSPI_MACRONIX_RAM_MODE,
                  wrap_size: OSPI_DIRECT, OSPI_WRAP_16BYTES, OSPI_WRAP_32BYTES
                           OSPI_WRAP_64BYTES, OSPI_WRAP_128BYTES
                  delay_hold_cycle: OSPI_DELAY_HOLD_NONE, OSPI_DELAY_HOLD_QUARTER_CYCLE
    \param[in]  cmd: 写状态寄存器123的命令
    \param[in]  *pdata: 写入的值
    \retval     none
*/
void OSPI_WRITE_STATUS_REGISTER(uint32_t ospi_periph, ospi_parameter_struct *ospi_struct, uint8_t cmd, uint8_t *pdata)
{
    ospi_regular_cmd_struct cmd_struct = {0};

    /* 初始化写状态寄存器命令 */
    cmd_struct.ins_mode = OSPI_INSTRUCTION_1_LINE;
    cmd_struct.addr_mode = OSPI_ADDRESS_NONE;
    cmd_struct.data_mode = OSPI_DATA_1_LINE;

    cmd_struct.addr_size = OSPI_ADDRESS_24_BITS;

    cmd_struct.operation_type = OSPI_OPTYPE_COMMON_CFG;
    cmd_struct.ins_size = OSPI_INSTRUCTION_8_BITS;
    cmd_struct.addr_dtr_mode = OSPI_ADDRDTR_MODE_DISABLE;
    cmd_struct.instruction = cmd;
    cmd_struct.address = 0U;
    cmd_struct.alter_bytes_mode = OSPI_ALTERNATE_BYTES_NONE;
    cmd_struct.alter_bytes_size = OSPI_ALTERNATE_BYTES_32_BITS;
    cmd_struct.alter_bytes_dtr_mode = OSPI_ABDTR_MODE_DISABLE;
    cmd_struct.data_dtr_mode = OSPI_DADTR_MODE_DISABLE;
    cmd_struct.nbdata = 1;
    cmd_struct.dummy_cycles = OSPI_DUMYC_CYCLES_0;

    /* 发送命令 */
    ospi_command_config(ospi_periph, ospi_struct, &cmd_struct);
    /* 数据传输 */
    ospi_transmit(ospi_periph, pdata);
}

/*!
    \brief      配置flash芯片支持QUAD SPI模式(单线)
    \param[in]  none
    \retval     none
*/
void OSPI_FLASH_ENTER_QSPI_MODE(void)
{
    
    //配置flash芯片支持Quad SPI模式    
    uint8_t qe = 0x02 ;
    OSPI_FLASH_WRITE_ENBALE(OSPI_INTERFACE, &ospi_struct);
    OSPI_WRITE_STATUS_REGISTER(OSPI_INTERFACE, &ospi_struct, GD25Q64CSIGR_WRITE_STATUS_REG2_CMD, &qe);
    
}

/*!
    \brief      向flash写入数据，页内写入，数据不能大于256字节(四线)
    \param[in]  ospi_periph: OSPIx(x=0,1)
    \param[in]  ospi_struct: OSPI parameter initialization stuct members of the structure
                             and the member values are shown as below:
                  prescaler: between 0 and 255
                  fifo_threshold: OSPI_FIFO_THRESHOLD_x (x = 1, 2, ..., 31, 32)
                  sample_shift: OSPI_SAMPLE_SHIFTING_NONE, OSPI_SAMPLE_SHIFTING_HALF_CYCLE
                  device_size: OSPI_MESZ_x_BYTES (x = 2, 4, 8, ..., 512, 1024)
                             OSPI_MESZ_x_KBS (x = 2, 4, 8, ..., 512, 1024)
                             OSPI_MESZ_x_MBS (x = 2, 4, 8, ..., 2048, 4096)
                  cs_hightime: OSPI_CS_HIGH_TIME_x_CYCLE (x = 1, 2, ..., 63, 64)
                  memory_type: OSPI_MICRON_MODE, OSPI_MACRONIX_MODE, OSPI_STANDARD_MODE
                             OSPI_MACRONIX_RAM_MODE,
                  wrap_size: OSPI_DIRECT, OSPI_WRAP_16BYTES, OSPI_WRAP_32BYTES
                           OSPI_WRAP_64BYTES, OSPI_WRAP_128BYTES
                  delay_hold_cycle: OSPI_DELAY_HOLD_NONE, OSPI_DELAY_HOLD_QUARTER_CYCLE
    \param[in]  pdata: pointer to data to be written
    \param[in]  addr: write start address
    \param[in]  data_size: size of data to write
    \retval     none
*/

void OSPI_FLASH_QUAD_PAGE_PROGRAM(uint32_t ospi_periph, ospi_parameter_struct *ospi_struct, uint8_t *pdata,
                             uint32_t addr, uint32_t data_size)
{
    ospi_regular_cmd_struct cmd_struct = {0};

    /* 初始化四线页编程命令 */
    cmd_struct.ins_mode = OSPI_INSTRUCTION_1_LINE;
    cmd_struct.addr_mode = OSPI_ADDRESS_1_LINE;
    cmd_struct.data_mode = OSPI_DATA_4_LINES;

    cmd_struct.instruction = GD25Q64CSIGR_QUAD_PAGE_PROG_CMD;
    cmd_struct.addr_size = OSPI_ADDRESS_24_BITS;

    cmd_struct.operation_type = OSPI_OPTYPE_COMMON_CFG;
    cmd_struct.ins_size = OSPI_INSTRUCTION_8_BITS;
    cmd_struct.addr_dtr_mode = OSPI_ADDRDTR_MODE_DISABLE;
    cmd_struct.address = addr;
    cmd_struct.alter_bytes_mode = OSPI_ALTERNATE_BYTES_NONE;
    cmd_struct.alter_bytes_size = OSPI_ALTERNATE_BYTES_32_BITS;
    cmd_struct.alter_bytes_dtr_mode = OSPI_ABDTR_MODE_DISABLE;
    cmd_struct.data_dtr_mode = OSPI_DADTR_MODE_DISABLE;
    cmd_struct.nbdata = data_size;
    cmd_struct.dummy_cycles = OSPI_DUMYC_CYCLES_0;

    /* 发送命令 */
    ospi_command_config(ospi_periph, ospi_struct, &cmd_struct);
    /* 数据传输 */
    ospi_transmit(ospi_periph, pdata);
}

/*!
    \brief      从flash中读取数据(四线)
    \param[in]  ospi_periph: OSPIx(x=0,1)
    \param[in]  ospi_struct: OSPI parameter initialization stuct members of the structure
                             and the member values are shown as below:
                  prescaler: between 0 and 255
                  fifo_threshold: OSPI_FIFO_THRESHOLD_x (x = 1, 2, ..., 31, 32)
                  sample_shift: OSPI_SAMPLE_SHIFTING_NONE, OSPI_SAMPLE_SHIFTING_HALF_CYCLE
                  device_size: OSPI_MESZ_x_BYTES (x = 2, 4, 8, ..., 512, 1024)
                             OSPI_MESZ_x_KBS (x = 2, 4, 8, ..., 512, 1024)
                             OSPI_MESZ_x_MBS (x = 2, 4, 8, ..., 2048, 4096)
                  cs_hightime: OSPI_CS_HIGH_TIME_x_CYCLE (x = 1, 2, ..., 63, 64)
                  memory_type: OSPI_MICRON_MODE, OSPI_MACRONIX_MODE, OSPI_STANDARD_MODE
                             OSPI_MACRONIX_RAM_MODE,
                  wrap_size: OSPI_DIRECT, OSPI_WRAP_16BYTES, OSPI_WRAP_32BYTES
                           OSPI_WRAP_64BYTES, OSPI_WRAP_128BYTES
                  delay_hold_cycle: OSPI_DELAY_HOLD_NONE, OSPI_DELAY_HOLD_QUARTER_CYCLE
    \param[in]  pdata: pointer to data to be read
    \param[in]  addr: read start address
    \param[in]  data_size: size of data to read
    \retval     none
*/
void OSPI_FLASH_QUAD_OUTPUT_FAST_READ(uint32_t ospi_periph, ospi_parameter_struct *ospi_struct, uint8_t *pdata,
                     uint32_t addr, uint32_t data_size)
{
    ospi_regular_cmd_struct cmd_struct = {0};

    /* 初始化四线读命令 */
    cmd_struct.ins_mode = OSPI_INSTRUCTION_1_LINE;
    cmd_struct.addr_mode = OSPI_ADDRESS_1_LINE;
    cmd_struct.data_mode = OSPI_DATA_4_LINES;
    cmd_struct.dummy_cycles = OSPI_DUMYC_CYCLES_8;

    cmd_struct.instruction = GD25Q64CSIGR_QUAD_OUTPUT_FAST_READ_CMD;
    cmd_struct.addr_size = OSPI_ADDRESS_24_BITS;
    cmd_struct.operation_type = OSPI_OPTYPE_COMMON_CFG;
    cmd_struct.ins_size = OSPI_INSTRUCTION_8_BITS;
    cmd_struct.addr_dtr_mode = OSPI_ADDRDTR_MODE_DISABLE;
    cmd_struct.address = addr;
    cmd_struct.alter_bytes_mode = OSPI_ALTERNATE_BYTES_NONE;
    cmd_struct.alter_bytes_size = OSPI_ALTERNATE_BYTES_32_BITS;
    cmd_struct.alter_bytes_dtr_mode = OSPI_ABDTR_MODE_DISABLE;
    cmd_struct.data_dtr_mode = OSPI_DADTR_MODE_DISABLE;
    cmd_struct.nbdata = data_size;

    /* 发送命令 */
    ospi_command_config(ospi_periph, ospi_struct, &cmd_struct);

    /* 接收数据 */
    ospi_receive(ospi_periph, pdata);
}

/*!
    \brief      enable memory mapped mode
    \param[in]  ospi_periph: OSPIx(x=0,1)
    \param[in]  ospi_struct: OSPI parameter initialization stuct members of the structure
                             and the member values are shown as below:
                  prescaler: between 0 and 255
                  fifo_threshold: OSPI_FIFO_THRESHOLD_x (x = 1, 2, ..., 31, 32)
                  sample_shift: OSPI_SAMPLE_SHIFTING_NONE, OSPI_SAMPLE_SHIFTING_HALF_CYCLE
                  device_size: OSPI_MESZ_x_BYTES (x = 2, 4, 8, ..., 512, 1024)
                             OSPI_MESZ_x_KBS (x = 2, 4, 8, ..., 512, 1024)
                             OSPI_MESZ_x_MBS (x = 2, 4, 8, ..., 2048, 4096)
                  cs_hightime: OSPI_CS_HIGH_TIME_x_CYCLE (x = 1, 2, ..., 63, 64)
                  memory_type: OSPI_MICRON_MODE, OSPI_MACRONIX_MODE, OSPI_STANDARD_MODE
                             OSPI_MACRONIX_RAM_MODE,
                  wrap_size: OSPI_DIRECT, OSPI_WRAP_16BYTES, OSPI_WRAP_32BYTES
                           OSPI_WRAP_64BYTES, OSPI_WRAP_128BYTES
                  delay_hold_cycle: OSPI_DELAY_HOLD_NONE, OSPI_DELAY_HOLD_QUARTER_CYCLE
    \param[in]  mode: flash interface mode
                only one parameter can be selected which is shown as below:
      \arg        SPI_MODE: SPI mode
      \arg        OSPI_MODE: OSPI mode
    \param[in]  addr_size: the size of address
    \retval     none
*/
void ospi_flash_memory_map_mode_enable(uint32_t ospi_periph, ospi_parameter_struct *ospi_struct)
{
    ospi_regular_cmd_struct cmd_struct = {0};

    /* initialize read command */
    cmd_struct.ins_mode = OSPI_INSTRUCTION_1_LINE;

    cmd_struct.instruction = GD25Q64CSIGR_QUAD_IO_FAST_READ_CMD;
    cmd_struct.addr_size = OSPI_ADDRESS_24_BITS;

    cmd_struct.operation_type = OSPI_OPTYPE_WRAP_CFG;
    cmd_struct.ins_size = OSPI_INSTRUCTION_8_BITS;
    cmd_struct.addr_mode = OSPI_ADDRESS_4_LINES;
    cmd_struct.addr_dtr_mode = OSPI_ADDRDTR_MODE_DISABLE;
    cmd_struct.alter_bytes_mode = OSPI_ALTERNATE_BYTES_NONE;
    cmd_struct.alter_bytes_size = OSPI_ALTERNATE_BYTES_32_BITS;
    cmd_struct.alter_bytes_dtr_mode = OSPI_ABDTR_MODE_DISABLE;
    cmd_struct.data_mode = OSPI_DATA_4_LINES;
    cmd_struct.data_dtr_mode = OSPI_DADTR_MODE_DISABLE;
    cmd_struct.dummy_cycles = OSPI_DUMYC_CYCLES_6;

    /* send the command */
    ospi_command_config(ospi_periph, ospi_struct, &cmd_struct);

    /* wait BUSY bit to 0 */
    while(RESET != ospi_flag_get(ospi_periph, OSPI_FLAG_BUSY)) {
    }

    /* configure OSPI memory mapped mode */
    ospi_functional_mode_config(ospi_periph, OSPI_MEMORY_MAPPED);
}

