#include <modules/resources.h>

GFont m_FontLCDHuge = NULL;
GFont m_FontLCDHuge_SizeIdx1 = NULL;
GFont m_FontSysTiny = NULL;
GFont m_FontSysTiny_SizeIdx1 = NULL;

GBitmap *m_BmpWifi = NULL;
GBitmap *m_BmpNoWifi = NULL;
GBitmap *m_BmpUsb = NULL;

GSize m_FaceSize;

void resources_construct()
{
    m_FontLCDHuge = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_FONT_LCD_36));
	m_FontLCDHuge_SizeIdx1 = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_FONT_LCD_48));
	m_FontSysTiny = fonts_get_system_font(FONT_KEY_GOTHIC_14);
	m_FontSysTiny_SizeIdx1 = fonts_get_system_font(FONT_KEY_GOTHIC_18);
	
	m_BmpWifi = gbitmap_create_with_resource(RESOURCE_ID_IMG_WIFI);
	m_BmpNoWifi = gbitmap_create_with_resource(RESOURCE_ID_IMG_NOWIFI);
	m_BmpUsb = gbitmap_create_with_resource(RESOURCE_ID_IMG_USB);
}

void resources_destruct()
{
    fonts_unload_custom_font(m_FontLCDHuge);
	fonts_unload_custom_font(m_FontLCDHuge_SizeIdx1);
	
	gbitmap_destroy(m_BmpWifi);
	gbitmap_destroy(m_BmpNoWifi);
	gbitmap_destroy(m_BmpUsb);
}
