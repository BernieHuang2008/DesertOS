#ifndef MORSE_LISTEN_H
#define MORSE_LISTEN_H

#include <Arduino.h>
#include "src/lib/libmorse/morse_analysis.h"

/* Function pointer type for morse processing callback */
typedef void (*MorseProcessCallback)(MorseProcessedResult result);

/* Global Vars */
extern unsigned long last_process_time;    // last process time
extern int zero_counter;   // counter for 'zero' input continous times
extern MorseProcessCallback morse_process_callback; // callback function for morse processing
extern bool button_data[6000];
extern short sample_len;

/* Methods */
void Morse_Listen_Config(int input_interval, int end_zero_count, MorseProcessCallback callback);
void Morse_Listen_Init();
void Morse_Listen_Loop(void* data);


#endif