#ifndef STARTSCREEN_H
#define STARTSCREEN_H

typedef enum
{
    ROLE_NONE = 0,
    ROLE_JAKE,
    ROLE_ROUTEPLANNER
} role_t;

void startscreen_init(void);
void startscreen_update(void);
role_t startscreen_get_role(void);

#endif /* STARTSCREEN_H */