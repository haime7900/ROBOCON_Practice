/**
 * @file    new_file.c
 * @brief   8.8 作业：流水灯报警系统。
 */
/* #define 是宏定义：编译前会把名字替换成后面的内容 */
#include "new_file.h"
#include "stm32h7xx_hal.h"
#include "buzzer.h"   /* 蜂鸣器驱动的函数声明 */
#include "led.h"      /* LED 驱动的函数声明 */

#define LED_COUNT   4U    /* 板载 LED 数量，U 表示 unsigned 无符号数 */
#define BLINK_TIMES 5U    /* 每颗 LED 闪烁次数 */
#define DELAY_MS    500U  /* LED 亮/灭持续时间，单位毫秒 */
#define BEEP_MS     300U  /* 蜂鸣器响一声的时长 */

void blink_led(uint8_t led_num, uint16_t times, uint32_t delay_ms)
{
  uint16_t i = 0U; /* 循环计数变量 */

  /* if 判断：LED 编号只允许 1~4 */
  if (led_num > LED_COUNT)
  {
    return; /* return 直接结束当前函数 */
  }

  /* for 循环：初始化; 判断条件; 每次循环后执行 */
  for (i = 0U; i < times; i++)
  {
    led_on(led_num);          /* 点亮指定 LED */
    HAL_Delay(delay_ms);      /* 延时一段时间 */
    led_off(led_num);         /* 熄灭指定 LED */
    HAL_Delay(delay_ms);
  }
}
void beep(uint32_t beep_ms)
{
  buzzer_on();          /* 打开蜂鸣器 */
  HAL_Delay(beep_ms);   /* 保持响一段时间 */
  buzzer_off();         /* 关闭蜂鸣器 */
}
void work(uint8_t led_num, uint16_t times, uint32_t delay_ms,uint32_t bpdelay)
{
  static uint32_t last_LED_tick=0U,last_beep_tick=0U;
  uint8_t LEDstatus=0U,beepstatus=0U;
  uint16_t i = 0U; /* 循环计数变量 */

  /* if 判断：LED 编号只允许 1~4 */
  if (led_num > LED_COUNT)
  {
    return; /* return 直接结束当前函数 */
  }
  while(i<times*2)
  {
    if(HAL_GetTick()-last_LED_tick>=delay_ms)
    {
      if(LEDstatus){led_off(led_num);LEDstatus=0;}
      else {led_on(led_num);LEDstatus=1;}
      last_LED_tick=HAL_GetTick();
			i++;
    }
    if(HAL_GetTick()-last_beep_tick>=bpdelay)
    {
      if(beepstatus){buzzer_off();beepstatus=0;}
      else {buzzer_on();beepstatus=1;}
      last_beep_tick=HAL_GetTick();
    }
  }
	led_off(led_num);buzzer_off();
}
void alarm_sys_func(uint8_t mode)
{
    switch (mode)
    {
        case 1: //模式1：待机
            break;
        case 2: //模式2：运行
            for(uint8_t i=1;i<5;i++)
            {
              blink_led(i, BLINK_TIMES, DELAY_MS);
            }
            break;
        case 3: //模式3：报警
             for(uint8_t i=1;i<5;i++)
            {
							work(i,BLINK_TIMES,DELAY_MS-400,BEEP_MS-200);//加快闪烁,这里亮灯和蜂鸣是同步的，也可以改变参数使其不同步
								buzzer_off();
            }
						break;
		}
}