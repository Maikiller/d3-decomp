extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141405370;
extern void *g_1413e0398;
extern void *g_1413ff850;
extern void *g_1413e0380;
extern char g_14170f140[];
extern char g_140fc6ead[];
extern char g_14170f200[];
extern char g_14170f2c0[];
extern char g_14170f380[];
void sub_140061340(void)
{
    sub_1401895e0(g_14170f140, g_140fc6ead, g_141405370, 0, 0, 1);
    sub_1401895e0(g_14170f200, g_140fc6ead, g_1413e0398, 8, 0, 1);
    sub_1401895e0(g_14170f2c0, g_140fc6ead, g_1413ff850, 0xc, 0, 1);
    sub_1401895e0(g_14170f380, 0, g_1413e0380, 0x1c, 0, 0);
}
}
