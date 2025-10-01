// new_lcd_c.cpp
// C++
#include "new_lcd.hpp"
#include "new_lcd_c.h"

// User allocates LCD object (e.g., LCD lcd;), passes pointer to C API
lcd_handle_t lcd_create_static(LCD* lcd, int type, int resolution, int rotation) {
    LCDConfig cfg{static_cast<LCDType>(type), static_cast<LCDResolution>(resolution), static_cast<LCDRotation>(rotation)};
    lcd->configure(cfg); // Add a configure() method to LCD for explicit config
    return lcd;
}

void lcd_destroy_static(lcd_handle_t handle) {
    // No-op for statically allocated objects
}

void lcd_init(lcd_handle_t handle) {
    static_cast<LCD*>(handle)->init();
}

void lcd_draw_pixel(lcd_handle_t handle, int x, int y, unsigned short color) {
    static_cast<LCD*>(handle)->drawPixel(x, y, color);
}

// ... other wrappers
