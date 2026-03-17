#pragma once

#define UB_HOLD_TIME 200    // время до перехода в состояние "удержание"
#define UB_STEP_TIME 200    // время до перехода в состояние "импульсное удержание"

#include <uButton.h>

namespace btns
{
    class _uButton : public uButton
    {
    public:
        _uButton(uint8_t pin) : uButton(pin) {}
        bool _click() { return press() || step(); }
    };

    _uButton up(D4);
    _uButton right(D2);
    _uButton left(D0);
    _uButton down(D1);

    void tick()
    {
        up.tick();
        right.tick();
        left.tick();
        down.tick();
    }
}