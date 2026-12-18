#include "encoderRead.hpp"
#include "utils.hpp"

namespace {
    uint8_t first;
    uint8_t second;
}

void init_encoder()
{
    pinMode(DT_pin, INPUT);
    pinMode(SW_pin, INPUT);
    pinMode(CLK_pin, INPUT);
}

int8_t update_encoder()
{
    uint8_t f = digitalReadFast(CLK_pin), s = digitalReadFast(DT_pin);

    if(first && !f && !second && s) {
        first = f; second = s;
        return 1;
    }
    if(second && !first && f && !s) {
        first = f; second = s;
        return -1;
    }

    if(f || s) {
        first = f;
        second = s;
    }

    return 0;
}

bool button_click()
{
    uint16_t count = 0;
    for(int i = 0; i < 256; ++i)
        count += (!digitalReadFast(SW_pin));

    return (count > 100);
}