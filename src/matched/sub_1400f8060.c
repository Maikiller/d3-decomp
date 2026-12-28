extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141405370;
extern void *g_1413e03a8;
extern void *g_1413e0380;
extern char g_1417c62a0[];
extern char g_140fc6ead[];
extern char g_1417c6360[];
extern char g_1417c6420[];
void sub_1400f8060(void)
{
    sub_1401895e0(g_1417c62a0, g_140fc6ead, g_141405370, 0, 0, 1);
    sub_1401895e0(g_1417c6360, g_140fc6ead, g_1413e03a8, 8, 0, 1);
    sub_1401895e0(g_1417c6420, 0, g_1413e0380, 0x10, 0, 0);
}
}
