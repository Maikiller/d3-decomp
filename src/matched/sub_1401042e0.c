extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_1413fc200;
extern void *g_1413e0398;
extern void *g_1413e0380;
extern char g_141800e00[];
extern char g_140fc6ead[];
extern char g_141800ec0[];
extern char g_141800f80[];
extern char g_141801040[];
void sub_1401042e0(void)
{
    sub_1401895e0(g_141800e00, g_140fc6ead, g_1413fc200, 0, 0, 1);
    sub_1401895e0(g_141800ec0, g_140fc6ead, g_1413e0398, 4, 0, 1);
    sub_1401895e0(g_141800f80, g_140fc6ead, g_1413e0398, 8, 0, 1);
    sub_1401895e0(g_141801040, 0, g_1413e0380, 0xc, 0, 0);
}
}
