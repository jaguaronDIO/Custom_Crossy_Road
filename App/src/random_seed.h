#ifndef RANDOM_SEED_H
#define RANDOM_SEED_H

extern unsigned int current_random_seed;

void set_random_seed(unsigned int seed);
unsigned int get_random_seed(void);
// void save_random_state(void);
// void restore_random_state(void);
void increase_random_seed(void);

#endif
