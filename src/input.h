#ifndef INPUT_H
#define INPUT_H

#define STEP 10000

#define MIN_DELAY 10000
#define MAX_DELAY 500000

#include "common.h"

void reset_stdin();
int read_keys_ingame(long*);
int read_initial_state(int current[HEIGHT][WIDTH]);

#endif