/**
 * @file    alarm.h
 * @brief   流水灯报警系统对外接口。
 *          三个模式：待机 / 运行 / 报警，由 g_alarm_mode 控制，
 *          主循环每轮调用一次 alarm_sys_tick() 推进。
 */
#ifndef ALARM_H
#define ALARM_H

#include <stdint.h>

/* 系统运行模式 */
typedef enum
{
    ALARM_MODE_IDLE  = 1,   /* 待机：不亮灯、不响铃 */
    ALARM_MODE_RUN   = 2,   /* 运行：只跑流水灯 */
    ALARM_MODE_ALARM = 3,   /* 报警：流水灯加速 + 蜂鸣器间隔报警 */
} alarm_mode_t;

/* 模式变量：调试时在 Watch 窗口修改即可实时切换 */
extern volatile alarm_mode_t g_alarm_mode;

/* 主循环每轮调用一次，内部按模式自动推进 */
void alarm_sys_tick(void);

#endif /* ALARM_H */
