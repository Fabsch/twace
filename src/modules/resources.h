#include <pebble.h>

extern GFont m_FontLCDHuge;
extern GFont m_FontLCDHuge_SizeIdx1;
extern GFont m_FontSysTiny;
extern GFont m_FontSysTiny_SizeIdx1;

extern GBitmap *m_BmpWifi;
extern GBitmap *m_BmpNoWifi;
extern GBitmap *m_BmpUsb;

extern GSize m_FaceSize;

void resources_construct();
void resources_destruct();
