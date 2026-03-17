#include "tft.h"
#include "maze.h"
#include "game.h"
#include "buzzer.h"

void setup()
{
    Serial.begin(115200);
    // pinMode(4, INPUT_PULLUP); // Инициализация первой кнопки
    // pinMode(5, INPUT_PULLUP); // Инициализация второй кнопки
    tft_init(); // Инициализируем дисплей
    maze::generate1(); // Генерируем лабиринт
    tft_draw_maze(); // Рисуем лабиринт
    buzzer::set(1);
    buzzer::init();
}

void loop()
{
    game::tick();
    buzzer::tick();
}