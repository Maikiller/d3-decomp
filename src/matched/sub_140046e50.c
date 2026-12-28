extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_1413e0390;
extern void *g_1413e03b8;
extern void *g_1413e0398;
extern void *g_1413e0380;
extern char g_14167b1a0[];
extern char g_140fc6ead[];
extern char g_14167b260[];
extern char g_14167b320[];
extern char g_14167b3e0[];
extern char g_14167b4a0[];
extern char g_14167b560[];
extern char g_14167b620[];
void sub_140046e50(void)
{
    sub_1401895e0(g_14167b1a0, g_140fc6ead, g_1413e0390, 0, 0, 1);
    sub_1401895e0(g_14167b260, g_140fc6ead, g_1413e0390, 0x10, 0, 1);
    sub_1401895e0(g_14167b320, g_140fc6ead, g_1413e0390, 0x20, 0, 1);
    sub_1401895e0(g_14167b3e0, g_140fc6ead, g_1413e0390, 0x30, 0, 1);
    sub_1401895e0(g_14167b4a0, g_140fc6ead, g_1413e03b8, 0x40, 0, 1);
    sub_1401895e0(g_14167b560, g_140fc6ead, g_1413e0398, 0x44, 0, 1);
    sub_1401895e0(g_14167b620, 0, g_1413e0380, 0x48, 0, 0);
}
}
