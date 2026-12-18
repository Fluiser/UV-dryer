#pragma once 
#include <Arduino.h>

#define DT_pin A1 
#define CLK_pin A2 
#define SW_pin A3 

void init_encoder();
int8_t update_encoder();
bool button_click();