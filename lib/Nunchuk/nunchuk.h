#ifndef NUNCHUK_H
#define NUNCHUK_H

#include <stdint.h>
#include <stdbool.h>

void nunchuk_init(void);
void nunchuk_update(void);
int8_t nunchuk_get_x_delta(void);
int8_t nunchuk_get_y_delta(void);
bool nunchuk_is_c_button_pressed(void);
bool nunchuk_is_z_button_pressed(void);

#endif /* NUNCHUK_H */