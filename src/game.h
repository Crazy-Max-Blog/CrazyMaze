#pragma once

#include "button.h"
#include "buzzer.h"

namespace game
{
    byte x = 0, y = 0;

    void init()
    {
    }

    void warningWall()
    {
        Serial.println("Warning: wall");
    }

    void winner()
    {
        Serial.println("Winner!");

        tft.fillRoundRect((128 - 16 * 6) / 2, (160 - 16 * 4) / 2, 16 * 6, 16 * 4, 5, ST7735_BLACK);

        centerText("You win!", 64, 80 - 10);
        centerText("Press UP key", 64, 80);
        centerText("to continue", 64, 80 + 10);

        buzzer::background_reader->stop();
        buzzer::mario_game_end_reader.start();

        while(!btns::up.readButton()) {btns::tick();buzzer::mario_game_end_reader.tick();yield();}

        tft.startWrite();

        maze::generate1(); // Генерируем лабиринт
        tft_draw_maze(); // Рисуем лабиринт

        x = 0;
        y = 0;

        buzzer::init();
    }

    void move(byte new_x, byte new_y)
    {
        if (new_x < 0 || new_x >= maze::width || new_y < 0 || new_y >= maze::height || maze::maze[new_y][new_x] == 1)
        {
            warningWall();
            return;
        }

        tft_draw_square_maze(x, y, 0);

        x = new_x;
        y = new_y;

        tft_draw_square_maze(x, y, 2);

        if(x == maze::width - 1 && y == maze::height - 1) {
            winner();
            return;
        }
    }

    void tick()
    {
        btns::tick();
        byte dx = 0, dy = 0;
        if (btns::up._click()) dy = -1;
        if (btns::right._click()) dx = 1;
        if (btns::left._click()) dx = -1;
        if (btns::down._click()) dy = 1;

        if (dx != 0 || dy != 0)
        {
            move(x + dx, y + dy);
        }
    }
}