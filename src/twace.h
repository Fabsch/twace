void graphics_draw_line2(GContext *ctx, GPoint p0, GPoint p1, int8_t width);
void calc_angled_line(int32_t angle, GPoint *p0, GPoint *p1, GPoint off, int32_t line_off, int32_t line_len);

void construct();
void destruct();

void timer_update_datetime_tick(struct tm *ticked_at, TimeUnits units_changed);

void root_layer_draw(Layer *layer, GContext *ctx);
void center_layer_draw(Layer *layer, GContext *ctx);

GRect get_centered(GSize size, GSize frame, bool center_x, bool center_y);
GRect get_centered_root(GSize size, bool center_x, bool center_y);

#define TIME_LEN 6

// offsets and lengths for hands
#define HAND_SEC_OFF 39
#define HAND_SEC_LEN 42

#define HAND_MIN_OFF 34
#define HAND_MIN_LEN 38

#define HAND_HOU_OFF 34
#define HAND_HOU_LEN 31

#define ANALOG_INDICATOR_W 3
#define ANALOG_INDICATOR_H 8
// TODO do this more dynamic
#define ANALOG_INDICATOR_D (168 / 2 - 3 - ANALOG_INDICATOR_H)

static const GPathInfo ANALOG_INDICATOR_PATH = {
	.num_points = 4,
	.points = (GPoint[]) {
		{ -(ANALOG_INDICATOR_W / 2), -ANALOG_INDICATOR_D },
		{  (ANALOG_INDICATOR_W / 2), -ANALOG_INDICATOR_D },
		{  (ANALOG_INDICATOR_W / 2), ANALOG_INDICATOR_H - ANALOG_INDICATOR_D },
		{ -(ANALOG_INDICATOR_W / 2), ANALOG_INDICATOR_H - ANALOG_INDICATOR_D }
	}
};
