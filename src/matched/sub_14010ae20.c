extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_1413e0370;
extern void *g_1413e03b8;
extern void *g_1413e0380;
extern char g_141862570[];
extern char g_140fc6ead[];
extern char g_141862630[];
extern char g_1418626f0[];
void sub_14010ae20(void)
{
    sub_1401895e0(g_141862570, g_140fc6ead, g_1413e0370, 0, 0, 1);
    sub_1401895e0(g_141862630, g_140fc6ead, g_1413e03b8, 0xc, 0, 1);
    sub_1401895e0(g_1418626f0, 0, g_1413e0380, 0x10, 0, 0);
}
}
