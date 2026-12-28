extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_1413e03b8;
extern void *g_141426470;
extern void *g_1413e0398;
extern void *g_1413e0380;
extern char g_1417c9ba0[];
extern char g_140fc6ead[];
extern char g_1417c9c60[];
extern char g_1417c9d20[];
extern char g_1417c9de0[];
void sub_1400f8ff0(void)
{
    sub_1401895e0(g_1417c9ba0, g_140fc6ead, g_1413e03b8, 0, 0, 1);
    sub_1401895e0(g_1417c9c60, g_140fc6ead, g_141426470, 4, 0, 1);
    sub_1401895e0(g_1417c9d20, g_140fc6ead, g_1413e0398, 0x20, 0, 1);
    sub_1401895e0(g_1417c9de0, 0, g_1413e0380, 0x24, 0, 0);
}
}
