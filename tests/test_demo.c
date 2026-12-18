#include <assert.h>
#include <math.h>
#include <stdio.h>
#include "../main/main.c"
#include "baseline_demo.c"
int main(void){
 app_main();
 assert(test_cfg.lvgl_port_cfg==7&&test_cfg.buffer_size==36000&&test_cfg.double_buffer);
 assert(test_cfg.flags.buff_dma&&!test_cfg.flags.buff_spiram&&!test_cfg.flags.sw_rotate);
 assert(test_ui_calls==1&&test_timer_ms==10&&test_off_calls==1&&test_delay==100&&test_brightness==50);
 /* Sequential 10 ms ticks preserve real filter cadence and gear rollover. */
 for(unsigned tick=0;tick<=12000;tick++){
 test_now=(int64_t)tick*10000;gauge_timer(NULL);
 float actual[2];for(unsigned i=0;i<2;i++)actual[i]=test_values[i];
 baseline_timer(NULL);for(unsigned i=0;i<2;i++)assert(actual[i]==test_values[i]);
 assert(test_values[0]>=0&&test_values[0]<=100);
 assert(test_values[1]>=11&&test_values[1]<=15);
 }
 puts("PASS old/new visible demo values over 12001 ticks and startup configuration (fake BSP/LVGL only)");
 return 0;
}
