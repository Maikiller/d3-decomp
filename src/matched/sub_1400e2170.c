extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_1413e03b8;
extern void *g_1413fc718;
extern void *g_1413e0380;
extern char g_1417c0e00[];
extern char g_140fc6ead[];
extern char g_1417c0ec0[];
extern char g_1417c0f80[];
void sub_1400e2170(void)
{
    sub_1401895e0(g_1417c0e00, g_140fc6ead, g_1413e03b8, 0, 0, 1);
    sub_1401895e0(g_1417c0ec0, g_140fc6ead, g_1413fc718, 4, 0, 1);
    sub_1401895e0(g_1417c0f80, 0, g_1413e0380, 0x19c, 0, 0);
}
}
