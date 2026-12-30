# usart 串口

通用异步收发传输器（Universal Asynchronous Receiver/Transmitter，USART）是一种用于串行通信的硬件模块。

```c
//串口0-USART0
#define  DEBUG_USARTX                   USART0
#define  DEBUG_USART_CLK                RCU_USART0
#define  DEBUG_USART_APBXCLKCMD         rcu_periph_clock_enable
#define  DEBUG_USART_BAUDRATE           115200
// USART GPIO 引脚宏定义
#define  DEBUG_USART_GPIO_APBXCLKCMD    rcu_periph_clock_enable
#define  DEBUG_USART_GPIO_CLK_TX           RCU_GPIOA
#define  DEBUG_USART_GPIO_CLK_RX           RCU_GPIOA
#define  DEBUG_USART_TX_GPIO_PORT         GPIOA   
#define  DEBUG_USART_TX_GPIO_PIN          GPIO_PIN_9
#define  DEBUG_USART_RX_GPIO_PORT         GPIOA
#define  DEBUG_USART_RX_GPIO_PIN          GPIO_PIN_10
#define  DEBUG_USART_TX_RX_GPIO_AF         GPIO_AF_7
#define  DEBUG_USART_IRQ                USART0_IRQn
#define  DEBUG_USART_IRQHANDLER         USART0_IRQHandler
```

## 需要先初始化

```c
 /**
  * @brief  USART GPIO 配置,工作参数配置
  * @param  无
  * @retval 无
  */
void USART_Config(void)
{
	// 打开GPIO外设的时钟
    DEBUG_USART_GPIO_APBXCLKCMD(DEBUG_USART_GPIO_CLK_TX);
    DEBUG_USART_GPIO_APBXCLKCMD(DEBUG_USART_GPIO_CLK_RX);
	
	// 打开串口外设的时钟
    DEBUG_USART_APBXCLKCMD(DEBUG_USART_CLK);
    
	// 将USART Tx的GPIO配置为推挽复用模式
    gpio_af_set(DEBUG_USART_TX_GPIO_PORT, DEBUG_USART_TX_RX_GPIO_AF, DEBUG_USART_TX_GPIO_PIN);
    gpio_mode_set(DEBUG_USART_TX_GPIO_PORT, GPIO_MODE_AF, GPIO_PUPD_PULLUP, DEBUG_USART_TX_GPIO_PIN);
    gpio_output_options_set(DEBUG_USART_TX_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, DEBUG_USART_TX_GPIO_PIN);
    
    // 将USART Rx的GPIO配置为浮空输入模式
    gpio_af_set(DEBUG_USART_RX_GPIO_PORT, DEBUG_USART_TX_RX_GPIO_AF, DEBUG_USART_RX_GPIO_PIN);
    gpio_mode_set(DEBUG_USART_RX_GPIO_PORT, GPIO_MODE_AF, GPIO_PUPD_PULLUP, DEBUG_USART_RX_GPIO_PIN);
    gpio_output_options_set(DEBUG_USART_RX_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, DEBUG_USART_RX_GPIO_PIN);

	// 配置串口的工作参数
    usart_deinit(DEBUG_USARTX);

	// 配置波特率
    usart_baudrate_set(DEBUG_USARTX, DEBUG_USART_BAUDRATE); 
	// 配置 针数据字长
    usart_word_length_set(DEBUG_USARTX,USART_WL_8BIT);
	// 配置停止位
    usart_stop_bit_set(DEBUG_USARTX,USART_STB_1BIT);
	// 配置校验位
    usart_parity_config(DEBUG_USARTX,USART_PM_NONE);
	// 配置硬件流控制
    usart_hardware_flow_rts_config(DEBUG_USARTX,USART_RTS_DISABLE);
    usart_hardware_flow_cts_config(DEBUG_USARTX,USART_CTS_DISABLE);
    
	// 配置工作模式，收发一起，使能串口接收中断
    usart_receive_config(DEBUG_USARTX, USART_RECEIVE_ENABLE);
    usart_transmit_config(DEBUG_USARTX, USART_TRANSMIT_ENABLE);
    
    // 串口中断优先级配置
	/* 配置中断源：USART 、配置抢占优先级、 配置响应优先级、使能中断通道*/
    nvic_irq_enable(DEBUG_USART_IRQ, 1U, 1U);
    
	// 使能串口
    usart_enable(DEBUG_USARTX);	      
}
```