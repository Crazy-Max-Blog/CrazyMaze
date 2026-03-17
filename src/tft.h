#pragma once

#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>

#include "images.h"
#include "maze.h"

// SCL->D5
// SDA->D7
// BLK->3V3
#define TFT_CS -1 // D3
#define TFT_DC D8
#define TFT_RST D6

Adafruit_ST7735 tft(TFT_CS, TFT_DC, TFT_RST);

void tft_draw_square_maze(int x, int y, byte v);
void tft_draw_square(int x, int y, byte v);

void draw_start() {
    // Рисуем заставку

    int w = 120;
    int h = 65;
    int startX = 0;
    int startY = 30;

    for (int y = 0; y < h; y++)
    {
        for (int j = y; j < 160; j++)
        {
            tft.setAddrWindow(startX, j + startY, w, 1);
            for (int x = 0; x < w; x++)
                tft.SPI_WRITE16(pgm_read_word(&label[y * w + x]));
        }
        delay(1);
    }
}

void tft_init()
{
    SPI.setFrequency(4000000ul);
    tft.initR(INITR_BLACKTAB);
    tft.fillScreen(ST77XX_BLACK);
    tft.setTextColor(ST77XX_GREEN);
    tft.setRotation(2);
    tft.fillScreen(0xFFFF);
    
    tft.startWrite();
    
    draw_start();

    for(int y = 0; y < 10; y++)
        for(int x = 0; x < 8; x++)
            tft_draw_square(x, y, (y + x) % 2);
}

bool point_in_square(int xp, int yp, int x, int y, int w, int h)
{
    return x <= xp and xp <= (x + w) and y <= yp and yp <= (y + h);
}

void _tft_draw_square(int x, int y, const uint16_t *image)
{
    byte a = 16;
    tft.setAddrWindow(x * a, y * a, a, a);
    for (int i = 0; i < a * a; i++)
        tft.SPI_WRITE16(pgm_read_word(&image[i]));
}



void tft_draw_square(int x, int y, byte v)
{
    const uint16_t* img;
    switch (v)
    {
        case 0: img = grass; break;
        case 1: img = box; break;
        case 2: img = cheburashka; break;
        default: img = grass; break;
    }
    _tft_draw_square(x, y, img);
}

void tft_draw_square_maze(int x, int y, byte v)
{
    tft_draw_square(x, y + 1, v);
}

void tft_draw_maze()
{
    for (byte y = 0; y < 9; y++)
        for (byte x = 0; x < 8; x++)
            tft_draw_square_maze(x, y, maze::maze[y][x]);
}

void centerText(String text, byte x, byte y) {
  int16_t x1, y1;
  uint16_t w, h;
  
  tft.getTextBounds(text, 0, 0, &x1, &y1, &w, &h);
  
  tft.setCursor(x - int(w / 2), y - int(h / 2));
  tft.print(text);
}