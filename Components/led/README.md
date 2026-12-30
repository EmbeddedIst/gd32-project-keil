# led

用来控制板卡上的`LED1` `LED2` `LED3` 灯.

```c
/* 定义LED连接的GPIO端口, 用户只需要修改下面的代码即可改变控制的LED引脚 */
// LED1
#define LED1_GPIO_PORT          GPIOD                   /* GPIO端口 */
#define LED1_GPIO_CLK_PORT 	    RCU_GPIOD               /* GPIO端口时钟 */
#define LED1_GPIO_PIN           GPIO_PIN_11             /* 连接到LED1的GPIO */

// LED2
#define LED2_GPIO_PORT          GPIOF                   /* GPIO端口 */
#define LED2_GPIO_CLK_PORT      RCU_GPIOF               /* GPIO端口时钟 */
#define LED2_GPIO_PIN           GPIO_PIN_7              /* 连接到LED2的GPIO */

// LED3
#define LED3_GPIO_PORT          GPIOD                   /* GPIO端口 */
#define LED3_GPIO_CLK_PORT      RCU_GPIOD               /* GPIO端口时钟 */
#define LED3_GPIO_PIN           GPIO_PIN_4              /* 连接到LED3的GPIO */
```

## 需要先初始化

```c
 /**
  * @brief  初始化控制LED的IO
  * @param  无
  * @retval 无
  */
void LED_GPIO_Config(void)
{

    /*开启LED相关的GPIO外设时钟*/
    rcu_periph_clock_enable(LED1_GPIO_CLK_PORT);
    rcu_periph_clock_enable(LED2_GPIO_CLK_PORT);
    rcu_periph_clock_enable(LED3_GPIO_CLK_PORT);

    /*选择要控制的GPIO引脚、设置GPIO模式为通用推挽输出、设置GPIO速率为50MHz*/
    gpio_mode_set(LED1_GPIO_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, LED1_GPIO_PIN);
    gpio_output_options_set(LED1_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, LED1_GPIO_PIN);
    
    /*选择要控制的GPIO引脚、设置GPIO模式为通用推挽输出、设置GPIO速率为50MHz*/
    gpio_mode_set(LED2_GPIO_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, LED2_GPIO_PIN);
    gpio_output_options_set(LED2_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, LED2_GPIO_PIN);
    
    /*选择要控制的GPIO引脚、设置GPIO模式为通用推挽输出、设置GPIO速率为50MHz*/
    gpio_mode_set(LED3_GPIO_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, LED3_GPIO_PIN);
    gpio_output_options_set(LED3_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, LED3_GPIO_PIN);
     
    /* 关闭所有led灯*/
    gpio_bit_set(LED1_GPIO_PORT, LED1_GPIO_PIN);
    gpio_bit_set(LED2_GPIO_PORT, LED2_GPIO_PIN);
    gpio_bit_set(LED3_GPIO_PORT, LED3_GPIO_PIN);
}
```