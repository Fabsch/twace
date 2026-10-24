GRect get_centered(GSize size, GSize frame, bool center_x, bool center_y);

void graphics_draw_line2(GContext *ctx, GPoint p0, GPoint p1, int8_t width);
void calc_angled_line(int32_t angle, GPoint origin, int32_t line_off, int32_t line_len, GPoint *p0, GPoint *p1);