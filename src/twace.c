#include <pebble.h>
#include <twace.h>

//---
// UI
Window *m_MainWin = NULL;
Layer *m_CenterLayer = NULL;
//---
// UI helper vars
char *str_TimeLayer = NULL;
//---


#define PAD_HUGE_FONT 6
#define PAD_TINY_FONT 1
#define PAD_TINY_SYSFONT 3
GFont *m_FontLCDTiny = NULL;
GFont *m_FontLCDHuge = NULL;
GFont *m_FontSysTiny = NULL;

GBitmap *m_BmpWifi = NULL;
GBitmap *m_BmpNoWifi = NULL;
GBitmap *m_BmpUsb = NULL;

GSize m_FaceSize;

GPath *m_AnalogIndicator = NULL;

//---

void ui_init()
{
	Layer *root = window_get_root_layer(m_MainWin);
	GSize center_size = GSize(85, 78);
	// CenterLayer
	GRect center_layer = get_centered_root(center_size, true, true);
	// extend the layer to the top, so that the time text can be properly drawn
	center_layer.origin.y -= PAD_HUGE_FONT;
	center_layer.size.h += PAD_HUGE_FONT;
	m_CenterLayer = layer_create(center_layer);
	layer_set_update_proc(m_CenterLayer, center_layer_draw);
	layer_add_child(root, m_CenterLayer);
}

GRect get_centered_root(GSize size, bool center_x, bool center_y)
{
	if (m_MainWin == NULL) return GRectZero;
	return get_centered(size, m_FaceSize, center_x, center_y);
}
GRect get_centered(GSize size, GSize frame, bool center_x, bool center_y)
{
	//APP_LOG(APP_LOG_LEVEL_DEBUG, "Center @ %d/%d with size %d/%d", frame.w, frame.h, size.w, size.h);
	GPoint centered = GPoint(frame.w / 2 - size.w / 2, frame.h / 2 - size.h / 2);
	return GRect(centered.x, centered.y, size.w, size.h);
}

void root_layer_draw(Layer *layer, GContext *ctx)
{
	// TODO draw analogue watch stuff around
	GRect bg_rect = layer_get_bounds(layer);
	GPoint center = grect_center_point(&bg_rect);
	int32_t tmp_angle;
	GPoint hand_start, hand_end;
	//APP_LOG(APP_LOG_LEVEL_DEBUG, "Root is {{%d,%d},{%d,%d}}", bg_rect.origin.x, bg_rect.origin.y, bg_rect.size.w, bg_rect.size.h);
	
	graphics_fill_rect(ctx, bg_rect, 0, 0); // draw bg
	graphics_context_set_fill_color(ctx, GColorWhite);
	// draw face
	#define NUM_INDIC 12
	for (int i = 0; i < NUM_INDIC; i++)
	{
		/*gpath_rotate_to(m_AnalogIndicator, TRIG_MAX_RATIO * (i + 1) / 12);
		gpath_draw_outline(ctx, m_AnalogIndicator);*/
		tmp_angle = TRIG_MAX_ANGLE * (i + 1) / NUM_INDIC;
		calc_angled_line(tmp_angle, &hand_start, &hand_end, center, ANALOG_INDICATOR_D, ANALOG_INDICATOR_H);
		graphics_context_set_stroke_color(ctx, GColorWhite);
		graphics_draw_line2(ctx, hand_start, hand_end, ANALOG_INDICATOR_W);
		
		/*calc_angled_line(tmp_angle, &hand_start, &hand_end, center, ANALOG_INDICATOR_D + 1, ANALOG_INDICATOR_H - 2);
		graphics_context_set_stroke_color(ctx, GColorBlack);
		graphics_draw_line2(ctx, hand_start, hand_end, 3);*/
	}
	graphics_context_set_stroke_color(ctx, GColorWhite);
	
	// begin time hand angle calc
	time_t nowstamp = time(NULL);
	struct tm *now = localtime(&nowstamp);
	
	// second hand
	tmp_angle = TRIG_MAX_ANGLE * now->tm_sec / 60;
	calc_angled_line(tmp_angle, &hand_start, &hand_end, center, HAND_SEC_OFF, HAND_SEC_LEN);
	graphics_draw_line2(ctx, hand_start, hand_end, 1);
	// minute hand
	tmp_angle = TRIG_MAX_ANGLE * now->tm_min / 60 + TRIG_MAX_ANGLE * now->tm_sec / 60 / 60;
	calc_angled_line(tmp_angle, &hand_start, &hand_end, center, HAND_MIN_OFF, HAND_MIN_LEN);
	graphics_draw_line2(ctx, hand_start, hand_end, 2);
	// hour hand
	tmp_angle = TRIG_MAX_ANGLE * (now->tm_hour % 12) / 12 + TRIG_MAX_ANGLE * now->tm_min / 12 / 60 + TRIG_MAX_ANGLE * now->tm_sec / 12 / 60 / 60;
	calc_angled_line(tmp_angle, &hand_start, &hand_end, center, HAND_HOU_OFF, HAND_HOU_LEN);
	graphics_draw_line2(ctx, hand_start, hand_end, 4);

	#define RECT_DIST 4
/*	GRect newrect;
	GColor lastcol = GColorBlack;
	for (int x = bg_rect.origin.x, y = bg_rect.origin.y, h = bg_rect.size.h, w = bg_rect.size.w; h > 1 && w > 1; x += RECT_DIST, y += RECT_DIST, h -= RECT_DIST * 2, w -= RECT_DIST * 2)
	{
		newrect = (GRect){ { x, y }, { w, h } };
		lastcol = (lastcol == GColorBlack ? GColorWhite : GColorBlack);
		graphics_context_set_fill_color(ctx, lastcol);
		graphics_fill_rect(ctx, newrect, 0, 0);
	}*/
}
void center_layer_draw(Layer *layer, GContext *ctx)
{
	#define CTMP_LEN 16
	char *ctmp = (char*)malloc(CTMP_LEN);
	time_t nowsecs = time(NULL);
	struct tm *now = localtime(&nowsecs);
	bool is_24h = clock_is_24h_style();
	
	uint8_t y_off = PAD_HUGE_FONT;
	GRect bounds = layer_get_bounds(layer);
	
	graphics_context_set_stroke_color(ctx, GColorWhite);
	
	//draw background and border
	graphics_fill_rect(ctx, GRect(0, y_off, bounds.size.w, bounds.size.h - y_off), 0, GCornerNone);
	graphics_draw_rect(ctx, GRect(0, y_off, bounds.size.w, bounds.size.h - y_off));
	
	// draw time
	//strftime(ctmp, TIME_LEN, "%k:%M", now);
	snprintf(ctmp, CTMP_LEN, (is_24h ? "%d:%02d" : "%2d:%02d"), (is_24h ? now->tm_hour : now->tm_hour % 12), now->tm_min);
	graphics_draw_text(ctx, ctmp, m_FontLCDHuge, GRect(0, 0, bounds.size.w, 1), GTextOverflowModeWordWrap, GTextAlignmentCenter, NULL);
	// draw PM if 12h and tm_hour >= 12
	if (!is_24h && now->tm_hour >= 12)
	{
		graphics_draw_text(ctx, "P", m_FontSysTiny, GRect(3, y_off - 1, 10, 10), GTextOverflowModeWordWrap, GTextAlignmentLeft, NULL);	
	}
	y_off += 35;
	graphics_draw_line(ctx, GPoint(0, y_off), GPoint(bounds.size.w, y_off));
	y_off++;
	// draw week day stuff
	char **wd = (char*[]){ "M", "T", "W", "T", "F", "S", "S" };
	uint8_t *wd_map = (uint8_t[]){ 1, 2, 3, 4, 5, 6, 0 }; // tm_wday mapped to wd array
	uint8_t x_off = 1, wd_width = (bounds.size.w) / 7;
	graphics_context_set_fill_color(ctx, GColorWhite);
	for (uint8_t i = 0; i < 7; i++)
	{
		bool is_today = ((uint8_t)now->tm_wday == wd_map[i]);
		if (is_today)
		{
			graphics_fill_rect(ctx, GRect(x_off, y_off, wd_width, wd_width), 0, GCornerNone);
			graphics_context_set_text_color(ctx, GColorBlack);
		}
		else graphics_context_set_text_color(ctx, GColorWhite);
		graphics_draw_text(ctx, wd[i], m_FontSysTiny, GRect(x_off, y_off - PAD_TINY_SYSFONT, wd_width, wd_width), GTextOverflowModeWordWrap, GTextAlignmentCenter, NULL);
		x_off += wd_width;
	}
	graphics_context_set_text_color(ctx, GColorWhite); // issues on Sundays otherwise :-)
	
	y_off += wd_width;
	graphics_draw_line(ctx, GPoint(0, y_off), GPoint(bounds.size.w, y_off));
	y_off++;
	// current day stuff
	/*strftime(ctmp, CTMP_LEN, "%a", now); // full day name
	graphics_draw_text(ctx, ctmp, m_FontLCDTiny, GRect(2, y_off - PAD_TINY_FONT, bounds.size.w, wd_width), GTextOverflowModeWordWrap, GTextAlignmentLeft, NULL);// not enough space */
	// unfortunately, there is no way to prevent zero or space padding in this strftime
	snprintf(ctmp, CTMP_LEN, "%d.%d.%d", now->tm_mday, now->tm_mon + 1, now->tm_year + 1900);
	graphics_draw_text(ctx, ctmp, m_FontSysTiny, GRect(0, y_off - PAD_TINY_SYSFONT, bounds.size.w, wd_width), GTextOverflowModeWordWrap, GTextAlignmentCenter, NULL);
	y_off += wd_width;
	graphics_draw_line(ctx, GPoint(0, y_off), GPoint(bounds.size.w, y_off));
	y_off++;
	
	// TODO possibly the *_peek ones do some more stuff internally? cache and recheck battery lifetime
	// here comes the BT and battery status
	BatteryChargeState bat = battery_state_service_peek();
	bool bt_rdy = bluetooth_connection_service_peek();
	if (bt_rdy) snprintf(ctmp, CTMP_LEN, "ON");
	else if (bat.is_charging && bat.charge_percent > 90) snprintf(ctmp, CTMP_LEN, "OF");
	else snprintf(ctmp, CTMP_LEN, "OFF");
	
	if (bt_rdy) graphics_draw_bitmap_in_rect(ctx, m_BmpWifi, GRect(1, y_off + 0, 18, 13));
	else graphics_draw_bitmap_in_rect(ctx, m_BmpNoWifi, GRect(1, y_off + 0, 18, 13));
	graphics_draw_text(ctx, ctmp, m_FontSysTiny, GRect(18, y_off + 1 - PAD_TINY_SYSFONT, bounds.size.w, wd_width), GTextOverflowModeWordWrap, GTextAlignmentLeft, NULL);
	
	snprintf(ctmp, CTMP_LEN, "%s%d%%", (bat.is_charging ? ">" : ""), bat.charge_percent);
	
	if (bat.is_plugged) graphics_draw_bitmap_in_rect(ctx, m_BmpUsb, GRect(bounds.size.w - 19, y_off + 3, 18, 9));
	else
	{
		// draw battery icon
		x_off = bounds.size.w - 20 + 4;
		graphics_draw_rect(ctx, GRect(x_off, y_off + 3, 12, 9)); // main icon
		graphics_fill_rect(ctx, GRect(x_off + 12, y_off + 3 + 2, 2, 5), 0, GCornerNone); // battery "nibble"
		graphics_fill_rect(ctx, GRect(x_off + 1, y_off + 4, 10 * bat.charge_percent / 100, 7), 0, GCornerNone);
	}
	graphics_draw_text(ctx, ctmp, m_FontSysTiny, GRect(0, y_off + 1 - PAD_TINY_SYSFONT, bounds.size.w - 17, wd_width), GTextOverflowModeWordWrap, GTextAlignmentRight, NULL);
	
	free(ctmp);
}

void timer_update_datetime_tick(struct tm *ticked_at, TimeUnits units_changed)
{
	//static bool is_initialized = false;
	//if (units_changed == MINUTE_UNIT || !is_initialized)
	{
		//snprintf(str_TimeLayer, TIME_LEN, "21:30");	
		//layer_mark_dirty(m_CenterLayer);
		layer_mark_dirty(window_get_root_layer(m_MainWin));
	}
	//is_initialized = true;
}

// both of these should always end in a change of the stuff to be drawn
// TODO: probably try out to draw over only the updated pixels? most likely won't work
void battery_state_change(BatteryChargeState state)
{
	layer_mark_dirty(m_CenterLayer);
}
void bt_state_change(bool connected)
{
	layer_mark_dirty(m_CenterLayer);
}

// main entry point
int main(void)
{
	construct();
	app_event_loop();
	destruct();
}

void win_main_load(Window *win)
{
	Layer *rootlayer = window_get_root_layer(m_MainWin);
	GRect bounds = layer_get_bounds(rootlayer);
	
	m_FaceSize = bounds.size;
	//APP_LOG(APP_LOG_LEVEL_DEBUG, "FaceSize: %d/%d", m_FaceSize.w, m_FaceSize.h);
	
	// init paths
	m_AnalogIndicator = gpath_create(&ANALOG_INDICATOR_PATH);
	gpath_move_to(m_AnalogIndicator, grect_center_point(&bounds));
	
	// init UI vars
	str_TimeLayer = malloc(TIME_LEN);

	// init UI
	ui_init();

	// set root layer's update procedure
	layer_set_update_proc(rootlayer, root_layer_draw);
}

void win_main_unload(Window *win)
{
	
}

void construct()
{
	m_MainWin = window_create();
	window_set_window_handlers(m_MainWin, (WindowHandlers) {
		.load = win_main_load,
		.unload = win_main_unload
	});
	
	m_FontLCDTiny = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_FONT_LCD_11));
	m_FontLCDHuge = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_FONT_LCD_36));
	m_FontSysTiny = fonts_get_system_font(FONT_KEY_GOTHIC_14);
	
	m_BmpWifi = gbitmap_create_with_resource(RESOURCE_ID_IMG_WIFI);
	m_BmpNoWifi = gbitmap_create_with_resource(RESOURCE_ID_IMG_NOWIFI);
	m_BmpUsb = gbitmap_create_with_resource(RESOURCE_ID_IMG_USB);
	
	// register tick event (TODO adapt to required tick time)
	tick_timer_service_subscribe(SECOND_UNIT, timer_update_datetime_tick);
	battery_state_service_subscribe(battery_state_change); // register battery event
	// TODO register tap event for possible future features
	bluetooth_connection_service_subscribe(bt_state_change); // register bluetooth connection event
	
	window_stack_push(m_MainWin, true);
}
void destruct()
{
	window_stack_pop(true);
	// TODO further cleanup
	layer_destroy(m_CenterLayer);
	window_destroy(m_MainWin);
	//
	gpath_destroy(m_AnalogIndicator);
	// tidy fonts
	fonts_unload_custom_font(m_FontLCDTiny);
	fonts_unload_custom_font(m_FontLCDHuge);
	
	gbitmap_destroy(m_BmpWifi);
	gbitmap_destroy(m_BmpNoWifi);
	gbitmap_destroy(m_BmpUsb);
	free(str_TimeLayer);
	
	// unsubscribe events
	tick_timer_service_unsubscribe();
	battery_state_service_unsubscribe();
	bluetooth_connection_service_unsubscribe();
}

void calc_angled_line(int32_t angle, GPoint *p0, GPoint *p1, GPoint off, int32_t line_off, int32_t line_len)
{
	p0->x = sin_lookup(angle) * (int32_t)line_off / TRIG_MAX_RATIO + off.x;
	p0->y = -cos_lookup(angle) * (int32_t)line_off / TRIG_MAX_RATIO + off.y;
	p1->x = sin_lookup(angle) * (int32_t)(line_off + line_len) / TRIG_MAX_RATIO + off.x;
	p1->y = -cos_lookup(angle) * (int32_t)(line_off + line_len) / TRIG_MAX_RATIO + off.y;
	//APP_LOG(APP_LOG_LEVEL_DEBUG, "AngledLine: %ddeg %d/%d->%d/%d", (int)angle, p0->x, p0->y, p1->x, p1->y);
}


// ripped off off Colin01 from the Pebble forums:
// http://forums.getpebble.com/discussion/comment/132110/#Comment_132110
// Draw line with width
// (Based on code found here http://rosettacode.org/wiki/Bitmap/Bresenham's_line_algorithm#C)
void graphics_draw_line2(GContext *ctx, GPoint p0, GPoint p1, int8_t width)
{
	// Order points so that lower x is first
	int16_t x0, x1, y0, y1;
	if (p0.x <= p1.x)
	{
		x0 = p0.x; x1 = p1.x; y0 = p0.y; y1 = p1.y;
	}
	else
	{
		x0 = p1.x; x1 = p0.x; y0 = p1.y; y1 = p0.y;
	}

	// Init loop variables
	int16_t dx = x1 - x0;
	int16_t dy = abs(y1 - y0);
	int16_t sy = y0 < y1 ? 1 : -1; 
	int16_t err = (dx > dy ? dx : -dy) / 2;
	int16_t e2;

	// Calculate whether line thickness will be added vertically or horizontally based on line angle
	int8_t xdiff, ydiff;

	if (dx > dy)
	{
		xdiff = 0;
		ydiff = width / 2;
	}
	else
	{
		xdiff = width / 2;
		ydiff = 0;
	}

	// Use Bresenham's integer algorithm, with slight modification for line width, to draw line at any angle
	while (true)
	{
		// Draw line thickness at each point by drawing another line 
		// (horizontally when > +/-45 degrees, vertically when <= +/-45 degrees)
		graphics_draw_line(ctx, GPoint(x0 - xdiff, y0 - ydiff), GPoint(x0 + xdiff, y0 + ydiff));

		if (x0 == x1 && y0 == y1) break;
		e2 = err;
		if (e2 > -dx) { err -= dy; x0++; }
		if (e2 < dy) { err += dx; y0 += sy; }
	}
}
