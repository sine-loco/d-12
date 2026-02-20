#ifndef INPUT_H
#define INPUT_H

#define STEP 10000

#define MIN_DELAY 10000
#define MAX_DELAY 500000

#include "common.h"

void reset_stdin();
int read_controls(long*);
int read_initial_matrix(int current[HEIGHT][WIDTH]);

#endif