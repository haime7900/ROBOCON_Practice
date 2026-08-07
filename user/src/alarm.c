/**
 * @file    alarm.c
 * @brief   流水灯报警系统：待机 / 运行 / 报警 三模式状态机。
 *          非阻塞实现：主循环每轮调用 alarm_sys_tick() 只推进一步，
 *          时间没到立即返回，因此修改 g_alarm_mode 可以瞬时切换模式。
 */
#include "alarm.h"
#include "led.h"
#include "buzzer.h"
#include "stm32h7xx_hal.h"

#define LED_COUNT        4U    /* 板载 LED 数量 */
#define BLINK_TIMES      5U    /* 运行/报警模式下每颗 LED 的闪烁次数 */
#define RUN_STEP_MS      500U  /* 运行模式：LED 亮/灭各持续的时间 */
#define ALARM_STEP_MS    100U  /* 报警模式：LED 加速后的亮/灭时间 */
#define BEEP_INTERVAL_MS 100U  /* 报警模式：蜂鸣器开/关切换周期 */

volatile alarm_mode_t g_alarm_mode = ALARM_MODE_RUN;

/* 状态机的全部"记忆"，集中在一个结构体里，跨调用保留 */
typedef struct
{
    uint8_t  led_id;        /* 当前操作的 LED（1~LED_COUNT） */
    uint8_t  led_is_on;     /* 当前 LED 点亮/熄灭 */
    uint8_t  blink_count;   /* 当前 LED 已完成的闪烁次数 */
    uint32_t last_led_ms;   /* 上次切换 LED 状态的时刻 */
    uint32_t last_beep_ms;  /* 上次切换蜂鸣器状态的时刻 */
    uint8_t  beep_is_on;    /* 蜂鸣器当前打开/关闭 */
} alarm_state_t;

static alarm_state_t s_alarm = { 0U };

/* 把状态清零：关灯关蜂鸣，从第一颗 LED 重新开始 */
static void alarm_reset_state(uint32_t now)
{
    led_off(s_alarm.led_id);
    buzzer_off();

    s_alarm.led_id       = 1U;
    s_alarm.led_is_on    = 0U;
    s_alarm.blink_count  = 0U;
    s_alarm.beep_is_on   = 0U;
    s_alarm.last_led_ms  = now;
    s_alarm.last_beep_ms = now;
}

/* 待机：不亮灯、不响铃 */
static void alarm_idle(void)
{
    led_off(s_alarm.led_id);
    buzzer_off();
}

/* 流水灯推进一步：每颗 LED 闪烁 BLINK_TIMES 次后切换到下一颗 */
static void led_flow_step(uint32_t now, uint32_t step_ms)
{
    if (now - s_alarm.last_led_ms < step_ms)
    {
        return;
    }
    s_alarm.last_led_ms = now;

    if (s_alarm.led_is_on == 0U)
    {
        led_on(s_alarm.led_id);
        s_alarm.led_is_on = 1U;
    }
    else
    {
        led_off(s_alarm.led_id);
        s_alarm.led_is_on = 0U;
        s_alarm.blink_count++;

        if (s_alarm.blink_count >= BLINK_TIMES)
        {
            s_alarm.blink_count = 0U;
            s_alarm.led_id++;
            if (s_alarm.led_id > LED_COUNT)
            {
                s_alarm.led_id = 1U;
            }
        }
    }
}

/* 蜂鸣器按固定周期开/关一次 */
static void beep_step(uint32_t now)
{
    if (now - s_alarm.last_beep_ms < BEEP_INTERVAL_MS)
    {
        return;
    }
    s_alarm.last_beep_ms = now;

    if (s_alarm.beep_is_on == 0U)
    {
        buzzer_on();
        s_alarm.beep_is_on = 1U;
    }
    else
    {
        buzzer_off();
        s_alarm.beep_is_on = 0U;
    }
}

/* 运行：只跑流水灯 */
static void alarm_run(uint32_t now)
{
    led_flow_step(now, RUN_STEP_MS);
}

/* 报警：流水灯加速 + 蜂鸣器间隔报警 */
static void alarm_alarm(uint32_t now)
{
    led_flow_step(now, ALARM_STEP_MS);
    beep_step(now);
}

/* 主循环入口：检测模式切换并推进对应模式 */
void alarm_sys_tick(void)
{
    static alarm_mode_t last_mode = ALARM_MODE_IDLE;
    uint32_t now = HAL_GetTick();

    /* 模式变了：先清掉旧状态，让新模式立刻生效 */
    if (g_alarm_mode != last_mode)
    {
        last_mode = g_alarm_mode;
        alarm_reset_state(now);
    }

    switch (g_alarm_mode)
    {
        case ALARM_MODE_IDLE:
            alarm_idle();
            break;
        case ALARM_MODE_RUN:
            alarm_run(now);
            break;
        case ALARM_MODE_ALARM:
            alarm_alarm(now);
            break;
        default:
            alarm_reset_state(now);
            break;
    }
}
