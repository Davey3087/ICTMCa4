#ifndef STARTSCREEN_H
#define STARTSCREEN_H

typedef enum {
    ROLE_NONE,
    ROLE_JAKE,
    ROLE_ROUTEPLANNER
} Role_t;

void startscreen_init(void);
void startscreen_update(void);
Role_t startscreen_get_role(void);

#endif