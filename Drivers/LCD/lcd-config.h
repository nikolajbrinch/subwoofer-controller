#ifndef __LCD_CONFIG_H_
#define __LCD_CONFIG_H_

/* choose a Hardware SPI port to use. */
#define LCD_HANDLE            hspi1

/* Pin connections. Use same names as in CubeMX */
#define LCD_DC                LCD_DC
#define LCD_RST               LCD_RST /* Disable if your display has no RST pin */
#define LCD_CS                LCD_CS  /* Disable if your display has no CS pin */
//#define LCD_BL              LCD_BL  /* Enable if you need backlight control */

#define USE_DMA                       /* Use DMA for transfers when possible */
//#define LCD_LOCAL_FB                /* Use local framebuffer. Needs a lot of ram, but removes flickering and redrawing glitches  */

//#define USE_ST7735                    /* LCD Selection */
#define USE_ST7789

#define LCD_ROTATION 3                /* XY rotation/mirroring. Valid values: 0...3 */

#ifdef USE_ST7735                     /* ST7735 LCD sizes */
  #define LCD_160X128
//#define LCD_128X128
//#define LCD_160X80
#elif defined USE_ST7789              /* ST7789 LCD sizes */
//#define LCD_135X240
//#define LCD_240X240
//  #define LCD_240X280
  #define LCD_240X320
#endif




#ifdef USE_ST7735
  #ifdef LCD_160X128
    #define LCD_X_SHIFT 0
    #define LCD_Y_SHIFT 0
    #if (LCD_ROTATION == 0) || (LCD_ROTATION == 2)
      #define LCD_WIDTH  128
      #define LCD_HEIGHT 160
    #elif (LCD_ROTATION == 1) || (LCD_ROTATION == 3)
      #define LCD_WIDTH  160
      #define LCD_HEIGHT 128
    #endif
  #elif defined LCD_128X128
    #define LCD_X_SHIFT 0
    #define LCD_Y_SHIFT 0
    #define LCD_WIDTH  128
    #define LCD_HEIGHT 128
  #elif defined LCD_160X80
    #define LCD_X_SHIFT 0
    #define LCD_Y_SHIFT 0
    #if (LCD_ROTATION == 0) || (LCD_ROTATION == 2)
      #define LCD_WIDTH  80
      #define LCD_HEIGHT 160
    #elif (LCD_ROTATION == 1) || (LCD_ROTATION == 3)
      #define LCD_WIDTH  160
      #define LCD_HEIGHT 80
    #endif
  #endif

  #if LCD_ROTATION == 0
    #ifdef LCD_160X80
      #define LCD_ROTATION_CMD (CMD_MADCTL_MX | CMD_MADCTL_MY | CMD_MADCTL_BGR)
    #else
      #define LCD_ROTATION_CMD (CMD_MADCTL_MX | CMD_MADCTL_MY | CMD_MADCTL_RGB)
    #endif
  #elif LCD_ROTATION == 1
    #ifdef LCD_160X80
      #define LCD_ROTATION_CMD (CMD_MADCTL_MY | CMD_MADCTL_MV | CMD_MADCTL_BGR)
    #else
      #define LCD_ROTATION_CMD (CMD_MADCTL_MY | CMD_MADCTL_MV | CMD_MADCTL_RGB)
    #endif
  #elif LCD_ROTATION == 2
    #ifdef LCD_160X80
      #define LCD_ROTATION_CMD (CMD_MADCTL_BGR)
    #else
      #define LCD_ROTATION_CMD (CMD_MADCTL_RGB)
    #endif
  #elif LCD_ROTATION == 3
    #ifdef LCD_160X80
      #define LCD_ROTATION_CMD (CMD_MADCTL_MX | CMD_MADCTL_MV | CMD_MADCTL_BGR)
    #else
      #define LCD_ROTATION_CMD (CMD_MADCTL_MX | CMD_MADCTL_MV | CMD_MADCTL_RGB)
    #endif
  #endif
#elif defined USE_ST7789
  #ifdef LCD_135X240
    #if (LCD_ROTATION == 0) || (LCD_ROTATION == 2)
      #define LCD_WIDTH  135
      #define LCD_HEIGHT 240
    #elif (LCD_ROTATION == 1) || (LCD_ROTATION == 3)
      #define LCD_WIDTH  240
      #define LCD_HEIGHT 135
    #endif
  #elif defined LCD_240X240
    #define LCD_WIDTH  240
    #define LCD_HEIGHT 240
    #define LCD_X_SHIFT 0
    #define LCD_Y_SHIFT 0
  #elif defined LCD_240X280
    #if (LCD_ROTATION == 0) || (LCD_ROTATION == 2)
      #define LCD_WIDTH  240
      #define LCD_HEIGHT 280
      #define LCD_X_SHIFT 0
      #define LCD_Y_SHIFT 0
    #elif (LCD_ROTATION == 1) || (LCD_ROTATION == 3)
      #define LCD_WIDTH  280
      #define LCD_HEIGHT 240
    #endif
  #elif defined LCD_240X320
    #if (LCD_ROTATION == 0) || (LCD_ROTATION == 2)
      #define LCD_WIDTH  240
      #define LCD_HEIGHT 320
      #define LCD_X_SHIFT 0
      #define LCD_Y_SHIFT 0
    #elif (LCD_ROTATION == 1) || (LCD_ROTATION == 3)
      #define LCD_WIDTH  320
      #define LCD_HEIGHT 240
    #endif
  #endif

  #if LCD_ROTATION == 0
    #define LCD_ROTATION_CMD (CMD_MADCTL_MX | CMD_MADCTL_MY | CMD_MADCTL_RGB)
    #ifdef LCD_135X240
      #define LCD_X_SHIFT 53
      #define LCD_Y_SHIFT 40
    #elif defined LCD_240X280
    #elif defined LCD_240X320
    #endif
  #elif LCD_ROTATION == 1
    #define LCD_ROTATION_CMD (CMD_MADCTL_MY | CMD_MADCTL_MV | CMD_MADCTL_RGB)
    #ifdef LCD_135X240
      #define LCD_X_SHIFT 40
      #define LCD_Y_SHIFT 52
    #elif defined LCD_240X280
    #elif defined LCD_240X320
    #endif
  #elif LCD_ROTATION == 2
    #define LCD_ROTATION_CMD (CMD_MADCTL_RGB)
    #ifdef LCD_135X240
      #define LCD_X_SHIFT 52
      #define LCD_Y_SHIFT 40
    #elif defined LCD_240X280
      #define LCD_X_SHIFT 20
      #define LCD_Y_SHIFT 0
    #elif defined LCD_240X320
      #define LCD_X_SHIFT 20
      #define LCD_Y_SHIFT 0
    #endif
  #elif LCD_ROTATION == 3
    #define LCD_ROTATION_CMD (CMD_MADCTL_MX | CMD_MADCTL_MV | CMD_MADCTL_RGB)
    #ifdef LCD_135X240
      #define LCD_X_SHIFT 40
      #define LCD_Y_SHIFT 53
    #elif defined LCD_240X280
      #define LCD_X_SHIFT 20
      #define LCD_Y_SHIFT 0
    #elif defined LCD_240X320
      #define LCD_X_SHIFT 0
      #define LCD_Y_SHIFT 0
    #endif
  #endif
#endif




#endif /* LCD_LCD_CONFIG_H_ */
