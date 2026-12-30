#ifndef __BSP_OSPI_H
#define	__BSP_OSPI_H


#include "gd32h7xx.h"

#define OSPI_INTERFACE           OSPI0

void OSPI_FLASH_INIT(uint32_t ospi_periph, ospi_parameter_struct *ospi_struct);

#endif /* __BSP_OSPI_H */

