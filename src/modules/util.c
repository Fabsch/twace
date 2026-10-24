#include <pebble.h>

#include <modules/resources.h>
#include <modules/util.h>

GRect get_centered(GSize size, GSize frame, bool center_x, bool center_y)
{
	//APP_LOG(APP_LOG_LEVEL_DEBUG, "Center @ %d/%d with size %d/%d", frame.w, frame.h, size.w, size.h);
	GPoint centered = GPoint(frame.w / 2 - size.w / 2, frame.h / 2 - size.h / 2);
	return GRect(centered.x, centered.y, size.w, size.h);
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
