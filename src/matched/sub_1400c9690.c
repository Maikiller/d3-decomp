extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_1413fc200;
extern void *g_1413fc1f8;
extern void *g_1413e0380;
extern char g_1417a0ff0[];
extern char g_140fc6ead[];
extern char g_1417a10b0[];
extern char g_1417a1170[];
void sub_1400c9690(void)
{
    sub_1401895e0(g_1417a0ff0, g_140fc6ead, g_1413fc200, 0, 0, 1);
    sub_1401895e0(g_1417a10b0, g_140fc6ead, g_1413fc1f8, 4, 0, 1);
    sub_1401895e0(g_1417a1170, 0, g_1413e0380, 8, 0, 0);
}
}
