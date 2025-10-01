// new_lcd_c.h
#pragma once

#ifdef __cplusplus
extern "C" {
#endif

typedef void* lcd_handle_t;

lcd_handle_t lcd_create(int type, int resolution, int rotation);
void lcd_destroy(lcd_handle_t handle);

void lcd_init(lcd_handle_t handle);
void lcd_draw_pixel(lcd_handle_t handle, int x, int y, unsigned short color);
// ... other functions

#ifdef __cplusplus
}
#endif
