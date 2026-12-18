/* Display/demo application. Gateway owns vehicle acquisition/accounting. */
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "bsp/esp-bsp.h"
#include "bsp/display.h"
#include "bsp_board_extra.h"
#include "lvgl.h"
#include "ui.h"
#include "esp_timer.h"
#include <math.h>

#define GAUGE_DEMO_MODE 1
#if GAUGE_DEMO_MODE != 1
#error "Live Gateway input is not implemented in this cleanup branch"
#endif

static void gauge_timer(lv_timer_t *timer)
{
    (void)timer;
    // 30-second up/down sweep for both display-only gauge inputs.
    uint32_t phase = (uint32_t)((esp_timer_get_time() / 1000) % 30000);
    uint32_t ramp = phase <= 15000 ? phase : 30000 - phase;
    float fraction = ramp / 15000.0f;
    ui_info2_set_values(fraction * 100.0f, 11.0f + fraction * 4.0f);
}

void app_main(void)
{
    bsp_display_cfg_t cfg = {
        .lvgl_port_cfg = ESP_LVGL_PORT_INIT_CONFIG(),
        .buffer_size = BSP_LCD_DRAW_BUFF_SIZE,
        .double_buffer = true,
        .flags = {
            .buff_dma = true,
            .buff_spiram = false,
            .sw_rotate = false,
        }
    };
    (void)bsp_display_start_with_config(&cfg);
    ui_init();
    lv_timer_create(gauge_timer, 10, NULL);
    bsp_display_backlight_off();
    vTaskDelay(pdMS_TO_TICKS(100));
    bsp_display_brightness_set(50);
}
