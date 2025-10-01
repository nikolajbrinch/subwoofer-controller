/*
 * new_lcd.hpp
 *
 *  Created on: Oct 1, 2025
 *      Author: neko
 */

#pragma once
#include "stm32f4xx_hal.h"
#include <cstdint>
#include "ugui.h"

enum class LCDType { ST7735, ST7789 };
enum class LCDResolution { R160x128, R128x128, R160x80, R240x240, R240x320, R135x240, R240x280 };
enum class LCDRotation { ROT_0, ROT_1, ROT_2, ROT_3 };
enum class DataMode : uint8_t {
    Mode8Bit = 0,
    Mode16Bit = 1
};

struct LCDConfig {
    LCDType type;
    LCDResolution resolution;
    LCDRotation rotation;
    bool useDMA;
    bool useFramebuffer;
    SPI_HandleTypeDef lcdHandle;
    // Pin assignments
};

class LCD {
public:
    explicit LCD(const LCDConfig& config);
    virtual ~LCD();

    virtual void configure(const LCDConfig& config) { config_ = config; }
    virtual void init();
    virtual void setRotation(LCDRotation rot);
    virtual void drawPixel(int16_t x, int16_t y, uint16_t color);
    virtual void drawPixelFb(int16_t x, int16_t y, uint16_t color);
    virtual void fillPixels(uint32_t pixels, uint16_t color);
    virtual std::function<void(uint32_t, uint16_t)> fillArea(int16_t x0, int16_t y0, int16_t x1, int16_t y1);
    virtual int8_t fill(uint16_t xSta, uint16_t ySta, uint16_t xEnd, uint16_t yEnd, uint16_t color);
    virtual int8_t drawLine(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, uint16_t color);
    virtual void drawImage(uint16_t x, uint16_t y, UG_BMP* bmp);
    virtual void putChar(uint16_t x, uint16_t y, char ch, UG_FONT* font, uint16_t color, uint16_t bgcolor);
    virtual void putStr(uint16_t x, uint16_t y, const char* str, UG_FONT* font, uint16_t color, uint16_t bgcolor);
    virtual void invertColors(bool invert);
    virtual void tearEffect(bool tear);
    virtual void setPower(bool power);

protected:
    LCDConfig config_;
    int width_;
    int height_;
    int x_shift_;
    int y_shift_;
    // SPI/DMA handles, framebuffer, etc.

private:
    void setAddressWindow(int16_t x0, int16_t y0, int16_t x1, int16_t y1);
    void writeCommand(uint8_t *cmd, uint8_t argc);
    void writeData(const uint8_t* data, size_t length);
    void setSPI_Size(int8_t size);// Other helper methods
    void setDMAMemMode(uint8_t memInc, uint8_t size);
};
