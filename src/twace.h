void graphics_draw_line2(GContext *ctx, GPoint p0, GPoint p1, int8_t width);
void calc_angled_line(int32_t angle, GPoint origin, int32_t line_off, int32_t line_len, GPoint *p0, GPoint *p1);

void construct();
void destruct();

void timer_update_datetime_tick(struct tm *ticked_at, TimeUnits units_changed);

void root_layer_draw(Layer *layer, GContext *ctx);
void center_layer_draw(Layer *layer, GContext *ctx);

GRect get_centered(GSize size, GSize frame, bool center_x, bool center_y);
GRect get_centered_root(GSize size, bool center_x, bool center_y);

#define TIME_LEN 6

#define CENTER_SIZE_LEVELS 2

#define ICO_BT_W 18
#define ICO_BT_H 13
#define ICO_CHG_W 18
#define ICO_CHG_H 9

// offsets and lengths for hands
#define HAND_SEC_OFF 39
#define HAND_SEC_LEN_PCT 96

#define HAND_MIN_OFF 34
#define HAND_MIN_LEN_PCT 85

#define HAND_HOU_OFF 34
#define HAND_HOU_LEN_PCT 75

#define ANALOG_INDICATOR_W 3
#define ANALOG_INDICATOR_H 8
