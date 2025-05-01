#include "random_seed.h"
#include <stdlib.h>

unsigned int current_random_seed = 1;
static unsigned int saved_random_seed = 1;

void set_random_seed(unsigned int seed) {
    current_random_seed = seed;
    srand(seed);
}

unsigned int get_random_seed(void) {
    return current_random_seed;
}

void increase_random_seed(void) {
    current_random_seed++;
    srand(current_random_seed);
}

// void save_random_state(void) {
//     saved_random_seed = current_random_seed;
// }

// void restore_random_state(void) {
//     current_random_seed = saved_random_seed;
//     srand(saved_random_seed);
// }
