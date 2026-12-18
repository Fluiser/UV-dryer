#include <Arduino.h>
#include <GyverOLED.h>
#include "encoderRead.hpp"
GyverOLED<SSD1306_128x64, OLED_NO_BUFFER> oled;


#define PWM_pin DD6

typedef decltype(millis()) TimeStamp_t;
typedef void (*func_state_cb)();
TimeStamp_t tt = 0;
int InputValue = 4;
int Time = 0;
int Power = 128;

void input_time_cb();
void input_power_cb();
void timer_work_cb();

void print_time(int seconds);

enum class STATE_M: uint8_t {
    INPUT_TIME = 0,
    INPUT_POWER = 1,
    TIMER_WORK = 2,

    _END_LABEL
} state;

func_state_cb callbacks[] = {input_time_cb, input_power_cb, timer_work_cb};

void setup() {
    pinMode(PWM_pin, OUTPUT);
    digitalWrite(PWM_pin, 0);

    init_encoder();

    Serial.begin(115200);

    state = STATE_M::INPUT_TIME;

    oled.init();        // инициализация
    oled.flipV(true);
    oled.flipH(true);

    oled.clear();       // очистка
    oled.setScale(3);   // масштаб текста (1..4)
    oled.home();        // курсор в 0,0
    oled.print("Привет!");
    delay(1000);
    oled.clear();
}

void loop() {
    uint8_t idx = static_cast<uint8_t>(state);

    if(idx < static_cast<uint8_t>(STATE_M::_END_LABEL))
        callbacks[idx]();
}

void input_time_cb()
{
    static TimeStamp_t lastTT = 0;
    InputValue += update_encoder();

    if(InputValue < 0) InputValue = 0;
    if(InputValue > 100) {
        oled.clear();
        oled.home();
        oled.print("???");
        delay(1500);
        oled.clear();
        InputValue = 0;
    }

    if((millis() - lastTT) >= 100) {
        int seconds = InputValue * 30;
        Time = seconds;

        oled.home();
        print_time(seconds);

        lastTT = millis();
    }

    int TimePressedButton = 0;
    for(; button_click(); ++TimePressedButton) {
        delay(25);
        if(TimePressedButton >= 30) break;
    }

    if(TimePressedButton >= 20) {
        state = STATE_M::INPUT_POWER;
    } else if(TimePressedButton >= 3) {
        state = STATE_M::TIMER_WORK;

    }

    if(state != STATE_M::INPUT_TIME) {
        oled.clear();
        delay(250);
    }
}
void input_power_cb()
{
    static TimeStamp_t lastTT = 0;
    static int step = 0;
    int newstep = 0;

    Power += (newstep = update_encoder())*10;

    if(newstep != 0) step = newstep;

    if(Power < 25) Power = 25;
    if(Power > 255) Power = 255;

    if((millis() - lastTT) >= 100) {
        if(step < 0) {
            oled.clear();
            newstep = step = 0;
        }

        oled.home();

        oled.print(Power);
        if(Power < 100)
            oled.print(' ');
        if(Power < 10)
            oled.print(' ');
        oled.println();
        oled.print(255);

        oled.fastLineH(63, 0, (Power >> 1), 1);

        lastTT = millis();
    }

    for(int i = 0; button_click(); ++i)
    {
        if(i > 2) {
            oled.clear();
            state = STATE_M::INPUT_TIME;
            delay(250);
            break;
        }
        delay(25);
    }
}
void timer_work_cb()
{
    analogWrite(PWM_pin, Power);
    static TimeStamp_t lastTT = 0;
    if((millis() - lastTT) >= 1000) {
        
        oled.setCursor(0, 3);
        print_time(--Time);

        //Просто анимация.
        // "магические" не влияют на функционал. Несущественно влияют на анимацию.
        for(int i = 0; i < 128; i += 3)
        {
            float a = (i + Time*3.14);
            a /= 5.0f;

            oled.line(i, 5 + sin(a)*5, i+3, 5+sin(a+0.3)*5);
        }

        if(Time <= 0) {
            analogWrite(PWM_pin, 0);

            state = STATE_M::INPUT_TIME;
            oled.clear();
            delay(250);
        }
        lastTT = millis();
    }

    for(int i = 0; button_click(); ++i)
    {
        if(i > 3) {
            analogWrite(PWM_pin, 0);
            oled.clear();
            state = STATE_M::INPUT_TIME;
            delay(550);
            break;
        }
        delay(25);
    }
}

void print_time(int seconds)
{
    if(seconds < (600))
        oled.print('0');
    oled.print(seconds/60);
    oled.print(':');

    seconds %= 60;
    if(seconds < 10)
        oled.print('0');
    oled.print(seconds);
}