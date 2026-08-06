#ifndef ALARM_SYS_H
#define ALARM_SYS_H

#include "stm32h7xx_hal.h"   /* 为了用 uint8_t 等类型 */

#ifdef __cplusplus
extern "C" {
#endif

void blink_led(uint8_t led_num, uint16_t times, uint32_t delay_ms);
void beep(uint32_t beep_ms);
void alarm_sys_func(uint8_t mode);
void work(uint8_t led_num, uint16_t times, uint32_t delay_ms,uint32_t bpdelay);
#ifdef __cplusplus
}
#endif

#endif /* ALARM_SYS_H */