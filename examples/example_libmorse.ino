#include <Arduino.h>
#include "src/lib/libmorse/morse_analysis.h"
#include <string>
using namespace std;

const int BUTTON_PIN = 34;

bool buttonState = 0;
bool data1[6000];
short sample_len = 0;

unsigned long last_process_time;
int zero_counter = 0;

const int DesertOS::Settings::INPUT_INTERVAL = 20;  // ms
const int DesertOS::Settings::END_ZERO_TIME = 1500; // ms

// auto calculated const
const int END_ZERO_CNT = DesertOS::Settings::END_ZERO_TIME / DesertOS::Settings::INPUT_INTERVAL;

void setup()
{
    pinMode(BUTTON_PIN, INPUT_PULLDOWN);

    last_process_time = millis();
}

void loop()
{

    if (millis() - last_process_time > DesertOS::Settings::INPUT_INTERVAL)
    {
        buttonState = digitalRead(BUTTON_PIN);
        data1[sample_len++] = buttonState;

        zero_counter++;
        if (buttonState)
        {
            zero_counter = 0;
        }

        if (zero_counter >= END_ZERO_CNT || sample_len == 6000)
        {
            printf("\n[info] detection end\n");
            string result = processMorse(MORSE_OUTPUT_TYPE::ORIGIN_SIGNAL, data1, sample_len);
            string result2 = processMorse(MORSE_OUTPUT_TYPE::DECODED_MESSAGE, data1, sample_len);

            printf("[info] Morse Signal: %s\n", result.c_str());
            printf("[info] Morse Message: %s\n", result2.c_str());

            sleep(3);
            printf("[info] detection resume\n");

            zero_counter = 0;
            sample_len = 0;
        }

        last_process_time = millis();
    }
}
