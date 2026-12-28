extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_1413e0398;
extern void *g_1413e03b8;
extern void *g_1413e0380;
extern char g_1417c0080[];
extern char g_140fc6ead[];
extern char g_1417c0140[];
extern char g_1417c0200[];
void sub_1400e25d0(void)
{
    sub_1401895e0(g_1417c0080, g_140fc6ead, g_1413e0398, 0, 0, 1);
    sub_1401895e0(g_1417c0140, g_140fc6ead, g_1413e03b8, 4, 0, 1);
    sub_1401895e0(g_1417c0200, 0, g_1413e0380, 8, 0, 0);
}
}
