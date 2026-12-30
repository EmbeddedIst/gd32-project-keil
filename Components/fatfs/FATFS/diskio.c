/*-----------------------------------------------------------------------*/
/* Low level disk I/O module SKELETON for FatFs     (C)ChaN, 2019        */
/*-----------------------------------------------------------------------*/
/* If a working storage control module is available, it should be        */
/* attached to the FatFs via a glue function rather than modifying it.   */
/* This is an example of glue functions to attach various exsisting      */
/* storage control modules to the FatFs module with a defined API.       */
/*-----------------------------------------------------------------------*/

#include "ff.h"			/* Obtains integer types */
#include "diskio.h"		/* Declarations of disk functions */
#include "bsp_ospi.h"
#include "bsp_ospi_gd25q64.h"
#include "bsp_ospi_test.h"
#include "usart/bsp_usart.h"


/* 为每个设备定义一个物理编号 */
#define ATA			    0     // 预留SD卡使用
#define SPI_FLASH		1     // 外部SPI Flash

static void Delay(__IO uint32_t nCount)	 //简单的延时函数
{
	for(; nCount != 0; nCount--);
}

/*-----------------------------------------------------------------------*/
/* 获取设备状态                                                          */
/*-----------------------------------------------------------------------*/

DSTATUS disk_status (
	BYTE pdrv		/* 物理编号 */
)
{
	DSTATUS status = STA_NOINIT;

	switch (pdrv) {
	case ATA:	/* SD CARD */
			break;        
    
	case SPI_FLASH :
      /* SPI Flash状态检测：读取SPI Flash 设备ID */
      if(GD25Q64CSIGR_FLASH_ID == OSPI_FLASH_READ_ID(OSPI_INTERFACE, &ospi_struct))
      {
         //printf("\r\n检测到串行flash GD25Q64CSIGR !\r\n");
         /* 设备ID读取结果正确 */
        status &= ~STA_NOINIT;
      }
      else
      {
        /* 设备ID读取结果错误 */
        status = STA_NOINIT;;
      }
			break;

		default:
			status = STA_NOINIT;

	}
	return status;
}



/*-----------------------------------------------------------------------*/
/* 设备初始化                                                            */
/*-----------------------------------------------------------------------*/

DSTATUS disk_initialize (
	BYTE pdrv				/* 物理编号 */
)
{
	DSTATUS status = STA_NOINIT;

    
	switch (pdrv) {
		case ATA:	         /* SD CARD */
			break;
    
		case SPI_FLASH:    /* SPI Flash */ 
            /* 初始化 OSPI/OSPIM  and GPIO */
            OSPI_FLASH_INIT(OSPI_INTERFACE, &ospi_struct);
            Delay(1000);
            /* 复位 ospi flash */
            OSPI_FLASH_RESET_ENABLE(OSPI_INTERFACE, &ospi_struct);
            Delay(1000);
            OSPI_FLASH_RESET_MEMORY(OSPI_INTERFACE, &ospi_struct);
            Delay(1000);	
            
            /* 获取SPI Flash芯片状态 */
            status=disk_status(SPI_FLASH);
			break;
      
		default:
			status = STA_NOINIT;
	}
	return status;
}



/*-----------------------------------------------------------------------*/
/* 读扇区：读取扇区内容到指定存储区                                              */
/*-----------------------------------------------------------------------*/

DRESULT disk_read (
	BYTE pdrv,		/* 设备物理编号(0..) */
	BYTE *buff,		/* 数据缓存区 */
	LBA_t sector,	/* 扇区首地址 */
	UINT count		/* 扇区个数(1..128) */
)
{
	DRESULT status = RES_PARERR;

	switch (pdrv) {
		case ATA:	/* SD CARD */
			break;
    
		case SPI_FLASH: 
        OSPI_FLASH_FAST_READ(OSPI_INTERFACE, &ospi_struct, buff, sector*4096+1, count*4096);
      status = RES_OK;
		break;
    
		default:
			status = RES_PARERR;
	}
	return status;
}



/*-----------------------------------------------------------------------*/
/* 写扇区：将数据写入指定扇区空间上                                      */
/*-----------------------------------------------------------------------*/

#if FF_FS_READONLY == 0

DRESULT disk_write (
	BYTE pdrv,			  /* 设备物理编号(0..) */
	const BYTE *buff,	/* 欲写入数据的缓存区 */
	LBA_t sector,		  /* 扇区首地址 */
	UINT count			  /* 扇区个数(1..128) */
)
{
  uint32_t write_addr; 
	DRESULT status = RES_PARERR;
	if (!count) {
		return RES_PARERR;		/* Check parameter */
	}

	switch (pdrv) {
		case ATA:	/* SD CARD */      
		break;

		case SPI_FLASH:
        OSPI_FLASH_AUTOPOLLING_MEM_READY(OSPI_INTERFACE, &ospi_struct);
        OSPI_FLASH_WRITE_ENBALE(OSPI_INTERFACE, &ospi_struct);
        OSPI_FLASH_BLOCK_ERASE(OSPI_INTERFACE, &ospi_struct, sector*4096, GD25Q64CSIGR_ERASE_4K);
        OSPI_FLASH_AUTOPOLLING_MEM_READY(OSPI_INTERFACE, &ospi_struct);
        SPI_FLASH_BufferWrite((uint8_t *)buff,sector*4096+1,count*4096);
        status = RES_OK;
		break;
    
		default:
			status = RES_PARERR;
	}
	return status;
}

#endif


/*-----------------------------------------------------------------------*/
/* 其他功能                                                              */
/*-----------------------------------------------------------------------*/

DRESULT disk_ioctl (
	BYTE pdrv,		/* 物理编号 */
	BYTE cmd,		  /* 控制指令 */
	void *buff		/* 写入或者读取数据地址指针 */
)
{
	DRESULT status = RES_PARERR;
	switch (pdrv) {
		case ATA:	/* SD CARD */
			break;
    
		case SPI_FLASH:
			switch (cmd) {
        /* 扇区数量：2048*4096/1024/1024=8(MB) */
        case GET_SECTOR_COUNT:
          *(DWORD * )buff = 2048;		
        break;
        /* 扇区大小  */
        case GET_SECTOR_SIZE :
          *(WORD * )buff = 4096;
        break;
        /* 同时擦除扇区个数 */
        case GET_BLOCK_SIZE :
          *(DWORD * )buff = 1;
        break;        
      }
      status = RES_OK;
		break;
    
		default:
			status = RES_PARERR;
	}
	return status;
}

/**
  * @brief  时间戳获取
  * @param  无
  * @retval 返回当前时间戳
  */
DWORD  get_fattime(void) {
	/* 返回当前时间戳 */
	return	  ((DWORD)(2015 - 1980) << 25)	/* Year 2015 */
			| ((DWORD)1 << 21)				/* Month 1 */
			| ((DWORD)1 << 16)				/* Mday 1 */
			| ((DWORD)0 << 11)				/* Hour 0 */
			| ((DWORD)0 << 5)				  /* Min 0 */
			| ((DWORD)0 >> 1);				/* Sec 0 */
}