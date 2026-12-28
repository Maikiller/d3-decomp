extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_1413e0398;
extern void *g_1413e03b8;
extern void *g_1413e0380;
extern char g_141475ba0[];
extern char g_140fc6ead[];
extern char g_141475c60[];
extern char g_141475d20[];
void sub_140031aa0(void)
{
    sub_1401895e0(g_141475ba0, g_140fc6ead, g_1413e0398, 0, 0, 1);
    sub_1401895e0(g_141475c60, g_140fc6ead, g_1413e03b8, 4, 0, 1);
    sub_1401895e0(g_141475d20, 0, g_1413e0380, 8, 0, 0);
}
}
