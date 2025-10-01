/*
 * new_lcd.cpp
 *
 *  Created on: Oct 1, 2025
 *      Author: neko
 */
#include "new_lcd.hpp"

#include "stm32f4xx_hal.h"
#include "ugui.h"

LCD::LCD(const LCDConfig &config) :
		config_(config) {
	// Set width_, height_, x_shift_, y_shift_ based on config.type and config.resolution
	// Initialize hardware handles if needed
}

LCD::~LCD() {
}

void LCD::init() {
#ifdef LCD_CS
  LCD_PIN(LCD_CS,SET);
#endif
#ifdef LCD_RST
  LCD_PIN(LCD_RST,RESET);
  HAL_Delay(1);
  LCD_PIN(LCD_RST,SET);
  HAL_Delay(200);
#endif
	UG_Init(&gui, &device);
#ifndef LCD_LOCAL_FB
	UG_DriverRegister(DRIVER_DRAW_LINE, LCD_DrawLine);
	UG_DriverRegister(DRIVER_FILL_FRAME, LCD_Fill);
	UG_DriverRegister(DRIVER_FILL_AREA, LCD_FillArea);
	UG_DriverRegister(DRIVER_DRAW_BMP, LCD_DrawImage);
#endif
	UG_FontSetHSpace(0);
	UG_FontSetVSpace(0);
	for (uint16_t i = 0; i < sizeof(init_cmd);) {
		writeCommand((uint8_t*) &init_cmd[i + 1], init_cmd[i]);
		i += init_cmd[i] + 2;
	}
	UG_FillScreen(C_BLACK);               //  Clear screen
	setPower(ENABLE);
	UG_Update();
}

void LCD::setRotation(LCDRotation rot) {
	// Set rotation, update MADCTL register
}

void LCD::drawPixel(int16_t x, int16_t y, uint16_t color) {
	if ((x < 0) || (x > LCD_WIDTH - 1) || (y < 0) || (y > LCD_HEIGHT - 1))
		return;

	uint8_t data[2] = { color >> 8, color & 0xFF };

	setAddressWindow(x, y, x, y);

	LCD_PIN(LCD_DC, SET);
#ifdef LCD_CS
	  LCD_PIN(LCD_CS,RESET);
	#endif
	HAL_SPI_Transmit(&LCD_HANDLE, data, sizeof(data), HAL_MAX_DELAY);
#ifdef LCD_CS
	  LCD_PIN(LCD_CS,SET);
	#endif
}

void LCD::drawPixelFb(int16_t x, int16_t y, uint16_t color) {
	if ((x < 0) || (x >= LCD_WIDTH) || (y < 0) || (y >= LCD_HEIGHT))
		return;

	fb[x + (y * LCD_WIDTH)] = color;
}

void LCD::fillPixels(uint32_t pixels, uint16_t color) {
	if (config_.useDMA && pixels > DMA_Min_Pixels) {
		writeData((uint8_t*) &color, pixels);
	} else {
		uint16_t fill[DMA_Min_Pixels]; // Use a pixel buffer for faster filling, removes overhead.
		for (uint32_t t = 0;
				t < (pixels < DMA_Min_Pixels ? pixels : DMA_Min_Pixels); t++) { // Fill the buffer with the color
			fill[t] = color;
		}
		while (pixels) {                                 // Send 64 pixel blocks
			uint32_t sz = (pixels < DMA_Min_Pixels ? pixels : DMA_Min_Pixels);
			writeData((uint8_t*) fill, sz);
			pixels -= sz;
		}
	}
}

std::function<void(uint32_t, uint16_t)> fillArea(int16_t x0, int16_t y0,
		int16_t x1, int16_t y1) {
	if (x0 == -1) {
		if (config_.useDMA) {
			setDMAMemMode(mem_increase, mode_8bit);
		} else {
			setSPI_Size (mode_8bit);
		}
		return nullptr;
	}
	setAddressWindow(x0, y0, x1, y1);
	if (config_.useDMA) {
		setDMAMemMode(mem_fixed, mode_16bit);
	} else {
		setSPI_Size (mode_16bit);
	}
	LCD_PIN(LCD_DC, SET);

	return [this](uint32_t pixels, uint16_t color) {
		this->fillPixels(pixels, color);
	};
}

int8_t LCD::fill(uint16_t xSta, uint16_t ySta, uint16_t xEnd, uint16_t yEnd,
		uint16_t color) {
	uint32_t pixels = (uint32_t) (xEnd - xSta + 1) * (yEnd - ySta + 1);
	setAddressWindow(xSta, ySta, xEnd, yEnd);
	if (config_.useDMA) {
		setDMAMemMode(mem_fixed, mode_16bit);
	} else {
		setSPI_Size (mode_16bit);
	}
	fillPixels(pixels, color);
	if (config_.useDMA) {
		setDMAMemMode(mem_increase, mode_8bit);
	} else {
		setSPI_Size (mode_8bit);
	}
	return UG_RESULT_OK;
}

int8_t LCD::drawLine(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1,
		uint16_t color) {
	if (x0 == x1) {                                   // If horizontal
		if (y0 > y1)
			swap(y0, y1);
	} else if (y0 == y1) {                              // If vertical
		if (x0 > x1)
			swap(x0, x1);
	} else {                           // Else, return fail, draw using software
		return UG_RESULT_FAIL;
	}

	fill(x0, y0, x1, y1, color);               // Draw using acceleration
	return UG_RESULT_OK;
}

void LCD::drawImage(uint16_t x, uint16_t y, UG_BMP *bmp) {
	uint16_t w = bmp->width;
	uint16_t h = bmp->height;
	if ((x > LCD_WIDTH - 1) || (y > LCD_HEIGHT - 1))
		return;
	if ((x + w - 1) > LCD_WIDTH - 1)
		return;
	if ((y + h - 1) > LCD_HEIGHT - 1)
		return;
	if (bmp->bpp != BMP_BPP_16)
		return;
	setAddressWindow(x, y, x + w - 1, y + h - 1);

	if (config_.useDMA) {
		setDMAMemMode(mem_increase, mode_16bit);
	} else {
		setSPI_Size (mode_16bit);
	}
	writeData((uint8_t*) bmp->p, w * h);
	if (config_.useDMA) {
		setDMAMemMode(mem_increase, mode_8bit);
	} else {
		setSPI_Size (mode_8bit);
	}
}

void LCD::putChar(uint16_t x, uint16_t y, char ch, UG_FONT *font,
		uint16_t color, uint16_t bgcolor) {
	UG_FontSelect(font);
	UG_PutChar(ch, x, y, color, bgcolor);
}

void LCD::putStr(uint16_t x, uint16_t y, const char *str, UG_FONT *font,
		uint16_t color, uint16_t bgcolor) {
	UG_FontSelect(font);
	UG_SetForecolor(color);
	UG_SetBackcolor(bgcolor);
	UG_PutString(x, y, str);
}

void LCD::invertColors(bool invert) {
	uint8_t cmd[] =
			{ (invert ? CMD_INVON /* INVON */: CMD_INVOFF /* INVOFF */) };
	writeCommand(cmd, sizeof(cmd) - 1);
}

void LCD::tearEffect(bool tear) {
	uint8_t cmd[] = { (tear ? 0x35 /* TEON */: 0x34 /* TEOFF */) };
	writeCommand(cmd, sizeof(cmd) - 1);
}

void LCD::setPower(bool power) {
	uint8_t cmd[] = { (power ? CMD_DISPON /* TEON */: CMD_DISPOFF /* TEOFF */) };
	writeCommand(cmd, sizeof(cmd) - 1);
}

void LCD::writeCommand(uint8_t *cmd, uint8_t argc) {
	setSPI_Size (mode_8bit);
	LCD_PIN(LCD_DC, RESET);
#ifdef LCD_CS
  LCD_PIN(LCD_CS,RESET);
#endif
	HAL_SPI_Transmit(&config_.lcdHandle, cmd, 1, HAL_MAX_DELAY);
	if (argc) {
		LCD_PIN(LCD_DC, SET);
		HAL_SPI_Transmit(&config_.lcdHandle, (cmd + 1), argc, HAL_MAX_DELAY);
	}
#ifdef LCD_CS
  LCD_PIN(LCD_CS,SET);
#endif
}

void LCD::writeData(uint8_t *buff, size_t buff_size) {
	LCD_PIN(LCD_DC, SET);
#ifdef LCD_CS
    LCD_PIN(LCD_CS, RESET);
#endif

	// Split data in small chunks because HAL can't send more than 64K at once
	while (buff_size > 0) {
		uint16_t chunk_size = buff_size > 65535 ? 65535 : buff_size;
		if (config_.useDMA && buff_size > DMA_Min_Pixels) {
			HAL_SPI_Transmit_DMA(&config_.lcdHandle, buff, chunk_size);
			while (HAL_DMA_GetState(config_.lcdHandle.hdmatx) != HAL_DMA_STATE_READY)
				;
			if (config.dma_mem_inc == mem_increase) {
				if (config.dma_sz == mode_16bit)
					buff += chunk_size;
				else
					buff += chunk_size * 2;
			}
		} else {
			HAL_SPI_Transmit(&config_.lcdHandle, buff, chunk_size, HAL_MAX_DELAY);
			if (config.spi_sz == mode_16bit)
				buff += chunk_size;
			else
				buff += chunk_size * 2;
		}
		buff_size -= chunk_size;
	}
#ifdef LCD_CS
    LCD_PIN(LCD_CS, SET);
#endif
}

void LCD::setAddressWindow(int16_t x0, int16_t y0, int16_t x1, int16_t y1) {
	int16_t x_start = x0 + LCD_X_SHIFT, x_end = x1 + LCD_X_SHIFT;
	int16_t y_start = y0 + LCD_Y_SHIFT, y_end = y1 + LCD_Y_SHIFT;

	/* Column Address set */
	{
		uint8_t cmd[] = { CMD_CASET, x_start >> 8, x_start & 0xFF, x_end >> 8,
				x_end & 0xFF };
		writeCommand(cmd, sizeof(cmd) - 1);
	}
	/* Row Address set */
	{
		uint8_t cmd[] = { CMD_RASET, y_start >> 8, y_start & 0xFF, y_end >> 8,
				y_end & 0xFF };
		writeCommand(cmd, sizeof(cmd) - 1);
	}
	{
		/* Write to RAM */
		uint8_t cmd[] = { CMD_RAMWR };
		writeCommand(cmd, sizeof(cmd) - 1);
	}
}

void LCD::setSPI_Size(int8_t size) {
	if (config.spi_sz != size) {
		__HAL_SPI_DISABLE(&config_.lcdHandle);
		config.spi_sz = size;
		if (size == mode_16bit) {
			config_.lcdHandle.Init.DataSize = SPI_DATASIZE_16BIT;
			config_.lcdHandle.Instance->CR1 |= SPI_CR1_DFF;
		} else {
			config_.lcdHandle.Init.DataSize = SPI_DATASIZE_8BIT;
			config_.lcdHandle.Instance->CR1 &= ~(SPI_CR1_DFF);
		}
	}
}

void LCD::setDMAMemMode(uint8_t memInc, uint8_t size) {
	setSPI_Size(size);
	if (config.dma_sz != size || config.dma_mem_inc != memInc) {
		config.dma_sz = size;
		config.dma_mem_inc = memInc;
		__HAL_DMA_DISABLE(config_.lcdHandle.hdmatx);;
#ifdef DMA_SxCR_EN
		while ((config_.lcdHandle.hdmatx->Instance->CR & DMA_SxCR_EN) != RESET)
			;
#elif defined DMA_CCR_EN
    while((config_.lcdHandle.hdmatx->Instance->CCR & DMA_CCR_EN) != RESET);
#endif
		if (memInc == mem_increase) {
			config_.lcdHandle.hdmatx->Init.MemInc = DMA_MINC_ENABLE;
#ifdef DMA_SxCR_EN
			config_.lcdHandle.hdmatx->Instance->CR |= DMA_SxCR_MINC;
#elif defined DMA_CCR_EN
			config_.lcdHandle.hdmatx->Instance->CCR |= DMA_CCR_MINC;
#endif
		} else {
			config_.lcdHandle.hdmatx->Init.MemInc = DMA_MINC_DISABLE;
#ifdef DMA_SxCR_EN
			config_.lcdHandle.hdmatx->Instance->CR &= ~(DMA_SxCR_MINC);
#elif defined DMA_CCR_EN
			config_.lcdHandle_.hdmatx->Instance->CCR &= ~(DMA_CCR_MINC);
#endif
		}

		if (size == mode_16bit) {
			config_.lcdHandle.hdmatx->Init.PeriphDataAlignment =
			DMA_PDATAALIGN_HALFWORD;
			config_.lcdHandle.hdmatx->Init.MemDataAlignment = DMA_MDATAALIGN_HALFWORD;
#ifdef DMA_SxCR_EN
			config_.lcdHandle.hdmatx->Instance->CR = (config_.lcdHandle.hdmatx->Instance->CR
					& ~(DMA_SxCR_PSIZE_Msk | DMA_SxCR_MSIZE_Msk))
					| (1 << DMA_SxCR_PSIZE_Pos | 1 << DMA_SxCR_MSIZE_Pos);
#elif defined DMA_CCR_EN
			config_.lcdHandle_.hdmatx->Instance->CCR = (config_.lcdHandle_.hdmatx->Instance->CCR & ~(DMA_CCR_PSIZE_Msk | DMA_CCR_MSIZE_Msk)) |
                                                   (1<<DMA_CCR_PSIZE_Pos | 1<<DMA_CCR_MSIZE_Pos);
#endif

		} else {
			config_.lcdHandle.hdmatx->Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
			config_.lcdHandle.hdmatx->Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
#ifdef DMA_SxCR_EN
			config_.lcdHandle.hdmatx->Instance->CR = (config_.lcdHandle.hdmatx->Instance->CR
					& ~(DMA_SxCR_PSIZE_Msk | DMA_SxCR_MSIZE_Msk));
#elif defined DMA_CCR_EN
			config_.lcdHandle_.hdmatx->Instance->CCR = (config_.lcdHandle_.hdmatx->Instance->CCR & ~(DMA_CCR_PSIZE_Msk | DMA_CCR_MSIZE_Msk));
#endif
		}
	}
}
