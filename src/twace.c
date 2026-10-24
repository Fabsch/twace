#include <pebble.h>
#include <twace.h>

#include <modules/resources.h>
#include <modules/util.h>
#include <windows/watchface_window.h>

// main entry point
int main(void)
{
	construct();
	app_event_loop();
	destruct();
}

void construct()
{
	resources_construct();

	watchface_window_construct();
}
void destruct()
{
	resources_destruct();

	watchface_window_destruct();
}
