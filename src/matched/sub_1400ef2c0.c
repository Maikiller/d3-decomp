extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141405370;
extern void *g_141401d00;
extern void *g_1413e0380;
extern char g_1417c6960[];
extern char g_140fc6ead[];
extern char g_1417c6a20[];
extern char g_1417c6ae0[];
void sub_1400ef2c0(void)
{
    sub_1401895e0(g_1417c6960, g_140fc6ead, g_141405370, 0, 0, 1);
    sub_1401895e0(g_1417c6a20, g_140fc6ead, g_141401d00, 8, 0, 1);
    sub_1401895e0(g_1417c6ae0, 0, g_1413e0380, 0x10, 0, 0);
}
}
