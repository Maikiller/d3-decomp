extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_1413e03b8;
extern void *g_1413e0398;
extern void *g_1413e0380;
extern char g_1416ca300[];
extern char g_140fc6ead[];
extern char g_1416ca3c0[];
extern char g_1416ca480[];
extern char g_1416ca540[];
extern char g_1416ca600[];
void sub_14004c6e0(void)
{
    sub_1401895e0(g_1416ca300, g_140fc6ead, g_1413e03b8, 0, 0, 1);
    sub_1401895e0(g_1416ca3c0, g_140fc6ead, g_1413e03b8, 4, 0, 1);
    sub_1401895e0(g_1416ca480, g_140fc6ead, g_1413e0398, 8, 0, 0x80001);
    sub_1401895e0(g_1416ca540, g_140fc6ead, g_1413e0398, 0xc, 0, 1);
    sub_1401895e0(g_1416ca600, 0, g_1413e0380, 0x10, 0, 0);
}
}
