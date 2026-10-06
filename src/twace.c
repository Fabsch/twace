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

GFont m_FontLCDHuge = NULL;
GFont m_FontLCDHuge_SizeIdx1 = NULL;
GFont m_FontSysTiny = NULL;
GFont m_FontSysTiny_SizeIdx1 = NULL;

GBitmap *m_BmpWifi = NULL;
GBitmap *m_BmpNoWifi = NULL;
GBitmap *m_BmpUsb = NULL;

GSize m_FaceSize;

//---
// Center Sizing
uint8_t m_CenterSizeIdx = 0;
uint8_t m_CenterSizeFactors[CENTER_SIZE_LEVELS] = { 100, 136 };
uint8_t m_CenterSizeLayerSizeWidths[CENTER_SIZE_LEVELS] = { 85, 115 };
uint8_t m_CenterSizeLayerSizeHeights[CENTER_SIZE_LEVELS] = { 78, 100 };
uint8_t m_CenterSizeLayerLCDFontPad[CENTER_SIZE_LEVELS] = { 6, 8 }; // top padding of the LCD font
uint8_t m_CenterSizeLayerTinyFontPad[CENTER_SIZE_LEVELS] = { 3, 5 }; // top padding of the small sys font
GFont *m_CenterSizeLayerLCDFonts[CENTER_SIZE_LEVELS] = { &m_FontLCDHuge, &m_FontLCDHuge_SizeIdx1 };
GFont *m_CenterSizeLayerTinyFonts[CENTER_SIZE_LEVELS] = { &m_FontSysTiny, &m_FontSysTiny_SizeIdx1 };

//---

void ui_init()
{
	Layer *root = window_get_root_layer(m_MainWin);
	GRect root_rect = layer_get_bounds(root);

	// determine sizing level of center layer
	if (root_rect.size.w > 180)
	{
		m_CenterSizeIdx = 1;
	}

	GSize center_size = GSize(m_CenterSizeLayerSizeWidths[m_CenterSizeIdx], m_CenterSizeLayerSizeHeights[m_CenterSizeIdx]);
	// CenterLayer
	GRect center_layer = get_centered_root(center_size, true, true);
	// extend the layer to the top, so that the time text can be properly drawn
	center_layer.origin.y -= m_CenterSizeLayerLCDFontPad[m_CenterSizeIdx];
	center_layer.size.h += m_CenterSizeLayerLCDFontPad[m_CenterSizeIdx];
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
	int32_t indic_dist_from_center = bg_rect.size.h / 2 - 3 - ANALOG_INDICATOR_H;
	int32_t d_to_center = center.y;
	int32_t tmp_angle, tmp_len;
	GPoint hand_start, hand_end;
	//APP_LOG(APP_LOG_LEVEL_DEBUG, "Root is {{%d,%d},{%d,%d}}", bg_rect.origin.x, bg_rect.origin.y, bg_rect.size.w, bg_rect.size.h);
	
	graphics_fill_rect(ctx, bg_rect, 0, 0); // draw bg
	graphics_context_set_fill_color(ctx, GColorWhite);
	// draw face
	#define NUM_INDIC 12
	for (int i = 0; i < NUM_INDIC; i++)
	{
		tmp_angle = TRIG_MAX_ANGLE * (i + 1) / NUM_INDIC;
		calc_angled_line(tmp_angle, center, indic_dist_from_center, ANALOG_INDICATOR_H, &hand_start, &hand_end);
		graphics_context_set_stroke_color(ctx, GColorWhite);
		graphics_draw_line2(ctx, hand_start, hand_end, ANALOG_INDICATOR_W);
		
		/*calc_angled_line(tmp_angle, center, ANALOG_INDICATOR_D + 1, ANALOG_INDICATOR_H - 2, &hand_start, &hand_end);
		graphics_context_set_stroke_color(ctx, GColorBlack);
		graphics_draw_line2(ctx, hand_start, hand_end, 3);*/
	}
	graphics_context_set_stroke_color(ctx, GColorWhite);
	
	// begin time hand angle calc
	time_t nowstamp = time(NULL);
	struct tm *now = localtime(&nowstamp);
	
	// second hand
	tmp_angle = TRIG_MAX_ANGLE * now->tm_sec / 60;
	tmp_len = HAND_SEC_LEN_PCT * d_to_center / 100 - HAND_SEC_OFF;
	calc_angled_line(tmp_angle, center, HAND_SEC_OFF, tmp_len, &hand_start, &hand_end);
	graphics_draw_line2(ctx, hand_start, hand_end, 1);
	// minute hand
	tmp_angle = TRIG_MAX_ANGLE * now->tm_min / 60 + TRIG_MAX_ANGLE * now->tm_sec / 60 / 60;
	tmp_len = HAND_MIN_LEN_PCT * d_to_center / 100 - HAND_MIN_OFF;
	calc_angled_line(tmp_angle, center, HAND_MIN_OFF, tmp_len, &hand_start, &hand_end);
	graphics_draw_line2(ctx, hand_start, hand_end, 2);
	// hour hand
	tmp_angle = TRIG_MAX_ANGLE * (now->tm_hour % 12) / 12 + TRIG_MAX_ANGLE * now->tm_min / 12 / 60 + TRIG_MAX_ANGLE * now->tm_sec / 12 / 60 / 60;
	tmp_len = HAND_HOU_LEN_PCT * d_to_center / 100 - HAND_HOU_OFF;
	calc_angled_line(tmp_angle, center, HAND_HOU_OFF, tmp_len, &hand_start, &hand_end);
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
	
	uint8_t y_off = m_CenterSizeLayerLCDFontPad[m_CenterSizeIdx];
	uint8_t tmp_off = 0;
	GRect bounds = layer_get_bounds(layer);
	
	graphics_context_set_stroke_color(ctx, GColorWhite);
	
	// draw background and border
	graphics_fill_rect(ctx, GRect(0, y_off, bounds.size.w, bounds.size.h - y_off), 0, GCornerNone);
	graphics_draw_rect(ctx, GRect(0, y_off, bounds.size.w, bounds.size.h - y_off));
	
	// draw time
	//strftime(ctmp, TIME_LEN, "%k:%M", now);
	snprintf(ctmp, CTMP_LEN, (is_24h ? "%d:%02d" : "%2d:%02d"), (is_24h ? now->tm_hour : now->tm_hour % 12), now->tm_min);
	graphics_draw_text(ctx, ctmp, *m_CenterSizeLayerLCDFonts[m_CenterSizeIdx], GRect(0, 0, bounds.size.w, 1), GTextOverflowModeWordWrap, GTextAlignmentCenter, NULL);
	// draw PM if 12h and tm_hour >= 12
	if (!is_24h && now->tm_hour >= 12)
	{
		graphics_draw_text(ctx, "P", *m_CenterSizeLayerTinyFonts[m_CenterSizeIdx], GRect(3, y_off - 1, 10, 10), GTextOverflowModeWordWrap, GTextAlignmentLeft, NULL);	
	}
	y_off += 35 * m_CenterSizeFactors[m_CenterSizeIdx] / 100;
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

		graphics_draw_text(ctx, wd[i], *m_CenterSizeLayerTinyFonts[m_CenterSizeIdx], GRect(x_off, y_off - m_CenterSizeLayerTinyFontPad[m_CenterSizeIdx], wd_width, wd_width), GTextOverflowModeWordWrap, GTextAlignmentCenter, NULL);

		if (is_today)
		{
			graphics_context_set_text_color(ctx, GColorWhite);
		}

		x_off += wd_width;
	}
	
	y_off += wd_width;
	graphics_draw_line(ctx, GPoint(0, y_off), GPoint(bounds.size.w, y_off));
	y_off++;

	// current day stuff
	snprintf(ctmp, CTMP_LEN, "%d.%d.%d", now->tm_mday, now->tm_mon + 1, now->tm_year + 1900);
	graphics_draw_text(ctx, ctmp, *m_CenterSizeLayerTinyFonts[m_CenterSizeIdx], GRect(0, y_off - m_CenterSizeLayerTinyFontPad[m_CenterSizeIdx], bounds.size.w, wd_width), GTextOverflowModeWordWrap, GTextAlignmentCenter, NULL);
	y_off += wd_width;
	graphics_draw_line(ctx, GPoint(0, y_off), GPoint(bounds.size.w, y_off));
	y_off++;
	
	// TODO possibly the *_peek ones do some more stuff internally? cache and recheck battery lifetime
	// here comes the BT and battery status
	BatteryChargeState bat = battery_state_service_peek();
	bool bt_rdy = bluetooth_connection_service_peek();
	if (bt_rdy) snprintf(ctmp, CTMP_LEN, "ON");
	else if (bat.is_charging && bat.charge_percent > 99) snprintf(ctmp, CTMP_LEN, "OF");
	else snprintf(ctmp, CTMP_LEN, "OFF");

	tmp_off = (wd_width - ICO_BT_H) / 2;
	
	if (bt_rdy) graphics_draw_bitmap_in_rect(ctx, m_BmpWifi, GRect(1, y_off + tmp_off, ICO_BT_W, ICO_BT_H));
	else graphics_draw_bitmap_in_rect(ctx, m_BmpNoWifi, GRect(1, y_off + tmp_off, ICO_BT_W, ICO_BT_H));
	graphics_draw_text(ctx, ctmp, *m_CenterSizeLayerTinyFonts[m_CenterSizeIdx], GRect(ICO_BT_W, y_off + 1 - m_CenterSizeLayerTinyFontPad[m_CenterSizeIdx], bounds.size.w, wd_width), GTextOverflowModeWordWrap, GTextAlignmentLeft, NULL);
	
	snprintf(ctmp, CTMP_LEN, "%s%d%%", (bat.is_charging ? ">" : ""), bat.charge_percent);
	uint8_t bat_ico_w = 10 * m_CenterSizeFactors[m_CenterSizeIdx] / 100, bat_ico_h = 7 * m_CenterSizeFactors[m_CenterSizeIdx] / 100;
	x_off = bounds.size.w - (bat_ico_w + 2 + 2 + 2); // width + border + nibble + padding

	if (bat.is_plugged)
	{
		tmp_off = (wd_width - ICO_CHG_H + 3 * 100 / m_CenterSizeFactors[m_CenterSizeIdx]) / 2;
		graphics_draw_bitmap_in_rect(ctx, m_BmpUsb, GRect(bounds.size.w - ICO_CHG_W - 1, y_off + tmp_off, ICO_CHG_W, ICO_CHG_H));
	}
	else
	{
		// draw battery icon
		graphics_draw_rect(ctx, GRect(x_off, y_off + 3, bat_ico_w + 2, bat_ico_h + 2)); // main icon
		graphics_fill_rect(ctx, GRect(x_off + bat_ico_w + 2, y_off + 3 + 2, 2, bat_ico_h + 2 - 2 * 2), 0, GCornerNone); // battery "nibble"
		graphics_fill_rect(ctx, GRect(x_off + 1, y_off + 3 + 1, bat_ico_w * bat.charge_percent / 100, bat_ico_h), 0, GCornerNone);
	}
	graphics_draw_text(ctx, ctmp, *m_CenterSizeLayerTinyFonts[m_CenterSizeIdx], GRect(0, y_off + 1 - m_CenterSizeLayerTinyFontPad[m_CenterSizeIdx], x_off - 1, wd_width), GTextOverflowModeWordWrap, GTextAlignmentRight, NULL);
	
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
	
	m_FontLCDHuge = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_FONT_LCD_36));
	m_FontLCDHuge_SizeIdx1 = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_FONT_LCD_48));
	m_FontSysTiny = fonts_get_system_font(FONT_KEY_GOTHIC_14);
	m_FontSysTiny_SizeIdx1 = fonts_get_system_font(FONT_KEY_GOTHIC_18);
	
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
	// tidy fonts
	fonts_unload_custom_font(m_FontLCDHuge);
	fonts_unload_custom_font(m_FontLCDHuge_SizeIdx1);
	
	gbitmap_destroy(m_BmpWifi);
	gbitmap_destroy(m_BmpNoWifi);
	gbitmap_destroy(m_BmpUsb);
	free(str_TimeLayer);
	
	// unsubscribe events
	tick_timer_service_unsubscribe();
	battery_state_service_unsubscribe();
	bluetooth_connection_service_unsubscribe();
}

void calc_angled_line(int32_t angle, GPoint origin, int32_t line_off, int32_t line_len, GPoint *p0, GPoint *p1)
{
	p0->x = sin_lookup(angle) * (int32_t)line_off / TRIG_MAX_RATIO + origin.x;
	p0->y = -cos_lookup(angle) * (int32_t)line_off / TRIG_MAX_RATIO + origin.y;
	p1->x = sin_lookup(angle) * (int32_t)(line_off + line_len) / TRIG_MAX_RATIO + origin.x;
	p1->y = -cos_lookup(angle) * (int32_t)(line_off + line_len) / TRIG_MAX_RATIO + origin.y;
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
