/** 
 * @file startscreen.cpp
 *
 * @brief Start screen, draw title, role selection and ready-up button
 */

#include <string.h>
#include "startscreen.h"
#include "display.h"
#include "nunchuk.h"

// Size of one character of the default font at text size 1
#define FONT_CHAR_WIDTH             (6U)
#define FONT_CHAR_HEIGHT            (8U)

#define TITLE_TEXT                  "Get Railed"
#define TITLE_SIZE                  (4U)
#define TITLE_Y                     (25)

#define ROLE_LABEL_TEXT             "Choose your role:"
#define ROLE_LABEL_SIZE             (2U)
#define ROLE_LABEL_Y                (80)

#define BUTTON_TEXT_SIZE            (2U)

#define ROLE_BUTTON_WIDTH           (150)
#define ROLE_BUTTON_HEIGHT          (40)
#define ROLE_BUTTON_Y               (105)
#define ROLE_BUTTON_GAP             (6)

// Hover outline drawn around the button the joystick is on (fits inside the gap)
#define HOVER_OUTLINE_OFFSET        (3)
#define HOVER_OUTLINE_THICKNESS     (2)

#define JAKE_BUTTON_TEXT            "Jake"
#define ROUTEPLANNER_BUTTON_TEXT    "Routeplanner"

#define START_BUTTON_TEXT           "Press (Z) to ready up!"
#define START_BUTTON_WIDTH          (280)
#define START_BUTTON_HEIGHT         (40)
#define START_BUTTON_Y              (170)

// Prototypes
static int16_t get_text_width(const char *p_text, uint8_t size_u8);
static void    draw_centered_text(int16_t pos_y_u16, const char *p_text,
                                  uint8_t size_u8);
static void    draw_button(int16_t pos_x_u16, int16_t pos_y_u16,
                           int16_t width_u16, int16_t height_u16,
                           const char *p_text, bool b_selected);
static int16_t get_role_button_x(role_t role);
static void    draw_hover_outline(role_t role, bool b_visible);
static void    draw_role_button(role_t role);

static role_t selected_role = ROLE_NONE;
static role_t hovered_role = ROLE_JAKE;

/*!
 * @brief Reset the role selection and draw start screen
 */
void startscreen_init(void)
{
    selected_role = ROLE_NONE;
    hovered_role = ROLE_JAKE;

    // Draw title
    draw_centered_text(TITLE_Y, TITLE_TEXT, TITLE_SIZE);

    // Draw role selection
    draw_centered_text(ROLE_LABEL_Y, ROLE_LABEL_TEXT, ROLE_LABEL_SIZE);
    draw_role_button(ROLE_JAKE);
    draw_role_button(ROLE_ROUTEPLANNER);
    draw_hover_outline(hovered_role, true);

    // Draw start button, centered
    int16_t start_button_x_u16 = (LCD_X_MAX - START_BUTTON_WIDTH) / 2;
    draw_button(start_button_x_u16, START_BUTTON_Y, START_BUTTON_WIDTH, 
                START_BUTTON_HEIGHT, START_BUTTON_TEXT, false);
}

/*!
 * @brief Handle nunchuk input for startscreen
 */
void startscreen_update(void)
{
    // Joystick left/right moves the hover outline between the role buttons
    const int8_t x_delta_u8 = nunchuk_get_x_delta();
    role_t new_hovered_role = hovered_role;

    if (x_delta_u8 < 0)
    {
        new_hovered_role = ROLE_JAKE;
    }
    else if (x_delta_u8 > 0)
    {
        new_hovered_role = ROLE_ROUTEPLANNER;
    }
    else
    {
        // Joystick centered, keep current hover
    }

    if (new_hovered_role != hovered_role)
    {
        draw_hover_outline(hovered_role, false);
        draw_hover_outline(new_hovered_role, true);
        hovered_role = new_hovered_role;
    }

    // C button selects the hovered role
    if (nunchuk_is_c_button_pressed() && (selected_role != hovered_role))
    {
        const role_t previous_role = selected_role;

        selected_role = hovered_role;

        if (ROLE_NONE != previous_role)
        {
            draw_role_button(previous_role);
        }

        draw_role_button(selected_role);
    }
}

/*!
 * @brief The selected role or ROLE_NONE is no role was chosen yet
 */
role_t startscreen_get_role(void)
{
    return selected_role;
}

/*!
 * @brief Width in pixels of a text in the default font
 */
static int16_t get_text_width(const char *p_text, uint8_t size_u8)
{
    return (uint16_t)(strlen(p_text) * FONT_CHAR_WIDTH * size_u8);
}

/*!
 * @brief Draw a text horizontally centred on the screen
 */
static void draw_centered_text(int16_t pos_y_u16, const char *p_text, uint8_t size_u8)
{
    const int16_t pos_x_u16 = (LCD_X_MAX - get_text_width(p_text, size_u8)) / 2;
    display_draw_text(pos_x_u16, pos_y_u16, size_u8, p_text);
}

/*!
 * @brief Draw a button with centered text.
 */
static void draw_button(int16_t pos_x_u16, int16_t pos_y_u16, int16_t width_u16, 
    int16_t height_u16, const char *p_text, bool b_selected)
{
    const int16_t text_x_u16 = 
        pos_x_u16 + (width_u16 - get_text_width(p_text, BUTTON_TEXT_SIZE)) / 2;
    const int16_t text_y_u16 = 
        pos_y_u16 + (height_u16 - FONT_CHAR_HEIGHT * BUTTON_TEXT_SIZE) / 2;

    if (b_selected)
    {
        // Black button with white text
        display_fill_rect(pos_x_u16, pos_y_u16, width_u16, height_u16);
        display_draw_text_inverted(text_x_u16, text_y_u16, BUTTON_TEXT_SIZE, p_text);
    }
    else
    {
        // Clear any previous fill, then draw double border with black text
        display_erase_rect(pos_x_u16, pos_y_u16, width_u16, height_u16);
        display_draw_rect(pos_x_u16, pos_y_u16, width_u16, height_u16);
        display_draw_rect(pos_x_u16 + 1, pos_y_u16 + 1, width_u16 - 2, height_u16 - 2);
        display_draw_text(text_x_u16, text_y_u16, BUTTON_TEXT_SIZE, p_text);
    }
}

/*!
 * @brief X position of role button
 */
static int16_t get_role_button_x(role_t role)
{
    // Center the two equally sized role buttons as a pair
    const int16_t jake_button_x_u16 = 
        (LCD_X_MAX - ((2 * ROLE_BUTTON_WIDTH) + ROLE_BUTTON_GAP)) / 2;

    if (role == ROLE_ROUTEPLANNER)
    {
        return jake_button_x_u16 + ROLE_BUTTON_WIDTH + ROLE_BUTTON_GAP;
    }
    return jake_button_x_u16;
}

/*!
 * @brief Draw or erase the hover outline around a role button
 */
static void draw_hover_outline(role_t role, bool b_visible)
{
    const int16_t button_x_u16 = get_role_button_x(role);

    for (int16_t i = 0; i < HOVER_OUTLINE_THICKNESS; i++)
    {
        const int16_t offset = HOVER_OUTLINE_OFFSET - i;
        const int16_t left_x_u16 = button_x_u16 - offset;
        const int16_t top_y_u16 = ROLE_BUTTON_Y - offset;
        const int16_t width_u16 = ROLE_BUTTON_WIDTH + (2 * offset);
        const int16_t height_u16 = ROLE_BUTTON_HEIGHT + (2 * offset);

        if (b_visible)
        {
            display_draw_fast_h_line(left_x_u16, top_y_u16, width_u16);
            display_draw_fast_h_line(left_x_u16, top_y_u16 + height_u16 - 1, width_u16);
            display_draw_fast_v_line(left_x_u16, top_y_u16, height_u16);
            display_draw_fast_v_line(left_x_u16 + width_u16 - 1, top_y_u16, height_u16);
        }
        else
        {
            display_erase_fast_h_line(left_x_u16, top_y_u16, width_u16);
            display_erase_fast_h_line(left_x_u16, top_y_u16 + height_u16 - 1, width_u16);
            display_erase_fast_v_line(left_x_u16, top_y_u16, height_u16);
            display_erase_fast_v_line(left_x_u16 + width_u16 - 1, top_y_u16, height_u16);
        }
    }
}

/*!
 * @brief Draw a role button in its current selected or unselected state
 */
static void draw_role_button(role_t role)
{
    const char *p_text = (role == ROLE_JAKE) ? JAKE_BUTTON_TEXT 
                                             : ROUTEPLANNER_BUTTON_TEXT;

    draw_button(get_role_button_x(role), ROLE_BUTTON_Y, ROLE_BUTTON_WIDTH, 
                ROLE_BUTTON_HEIGHT, p_text, selected_role == role);
}