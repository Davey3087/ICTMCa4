#include "JakeUI.h"
#include "display.h"
#include "score.h"

#define lane_devider_zero_x1_position 10
#define lane_devider_zero_x2_position 20
#define lane_devider_zero_y1_position 10
#define lane_devider_zero_y2_position 20

void draw_jake_ui()
{
    display_draw_rect(lane_devider_zero_x1_position, lane_devider_zero_y1_position, lane_devider_zero_x2_position, lane_devider_zero_y2_position);

}