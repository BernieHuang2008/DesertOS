#include "src/lib/libmorse/libmorse.h"
#include "morse_listen.h"
#include "src/settings.h"
#include "src/debug.h"
#include <iostream>
using namespace std;

/* Global Vars */
unsigned long last_process_time;                       // last process time
int zero_counter;                                      // counter for 'zero' input continous times
MorseProcessCallback morse_process_callback = nullptr; // callback function for morse processing
bool button_data[6000];
short sample_len = 0;

/* Methods */
void Morse_Listen_Config(int input_interval, int end_zero_count, MorseProcessCallback callback)
{
    DesertOS::Settings::INPUT_INTERVAL = input_interval;
    DesertOS::Settings::END_ZERO_TIME = end_zero_count;
    morse_process_callback = callback;
}

void Morse_Listen_Init()
{
    last_process_time = millis();
    zero_counter = 0;
}

void Morse_Listen_Loop(void* data)
{
    if (millis() - last_process_time > DesertOS::Settings::INPUT_INTERVAL)
    {
        int buttonState = digitalRead(MORSE_INPUT_PIN);
        button_data[sample_len++] = buttonState;

        zero_counter++;
        if (buttonState)
        {
            zero_counter = 0;
        }

        if (zero_counter * DesertOS::Settings::INPUT_INTERVAL >= DesertOS::Settings::END_ZERO_TIME || sample_len == 6000)
        {
            Debug("\n[info] detection end\n");

            // process
            MorseProcessedResult result = processMorse(button_data, sample_len, DesertOS::Settings::INPUT_THRESHOLD, DesertOS::Settings::SPACE_THRESHOLD);
            Debug("[info] Morse Signal: %s\n", result.originSignal.c_str());
            Debug("[info] Morse Message: %s\n", result.decodedMessage.c_str());

            // Call callback
            if (morse_process_callback != nullptr)
            {
                morse_process_callback(result);
            }

            Debug("[info] detection resume\n");

            zero_counter = 0;
            sample_len = 0;
        }

        last_process_time = millis();
    }
}