extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_14140aa40;
extern void *g_1413e0398;
extern void *g_1413e0380;
extern char g_1417a3520[];
extern char g_140fc6ead[];
extern char g_1417a35e0[];
extern char g_1417a36a0[];
void sub_1400ca760(void)
{
    sub_1401895e0(g_1417a3520, g_140fc6ead, g_14140aa40, 0xc, 0, 1);
    sub_1401895e0(g_1417a35e0, g_140fc6ead, g_1413e0398, 0x44, 0, 1);
    sub_1401895e0(g_1417a36a0, 0, g_1413e0380, 0x48, 0, 0);
}
}
