#ifndef JAKE_H
#define JAKE_H

#include <stdint.h>

int8_t jake_update_position(void);
void jake_reset_position(void);
int8_t jake_get_position(void);

#endif /* JAKE_H */