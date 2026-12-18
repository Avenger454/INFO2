# Display sources and preserved visual assets only.
idf_component_register(
    SRCS 
        "main.c"
        "display_dsi_compat.c"
        "tach_ui/ui.c"
        "tach_ui/screens/ui_Screen1.c"
        "tach_ui/fonts/tach_digits.c"
        "tach_ui/fonts/info2_digits_80.c"
        "tach_ui/fonts/info2_digits_64.c"
        "tach_ui/images/ui_img_1656279599.c"
        "tach_ui/fonts/ui_font_DotoLarge.c"
        "tach_ui/fonts/ui_font_Doto_48.c"
        "tach_ui/fonts/school_bell_48.c"
        "tach_ui/images/ui_img_sti_logo_png.c"
        "tach_ui/boot/boot_screen.c"

    INCLUDE_DIRS "./tach_ui" "."
    EMBED_FILES "tach_ui/images/info2_face.rgb565"
)

# Preserve the hardware-validated P4 DSI wrapper and archive extraction flags.
target_link_libraries(${COMPONENT_LIB} INTERFACE
    "-Wl,--wrap=esp_lcd_new_dsi_bus"
    "-Wl,--undefined=__wrap_esp_lcd_new_dsi_bus"
)
