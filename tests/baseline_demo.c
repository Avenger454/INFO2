/* Test-only prior active callback from this repo main; not firmware. */
static void baseline_timer(lv_timer_t * t) {
    (void)t;
#if GAUGE_DEMO_MODE
    // 30-second up/down sweep for both display-only gauge inputs.
    uint32_t phase = (uint32_t)((esp_timer_get_time() / 1000) % 30000);
    uint32_t ramp = phase <= 15000 ? phase : 30000 - phase;
    float fraction = ramp / 15000.0f;
    ui_info2_set_values(fraction * 100.0f, 11.0f + fraction * 4.0f);
#else
    // Battery voltage needs a verified source; do not substitute a demo value.
    ui_info2_set_values(g_gauge_data.fuel_level_pct, NAN);
#endif
}
