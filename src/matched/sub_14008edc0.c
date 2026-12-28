extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_1413fc708;
extern void *g_1413e0398;
extern void *g_1413e0380;
extern char g_141766020[];
extern char g_140fc6ead[];
extern char g_1417660e0[];
extern char g_1417661a0[];
void sub_14008edc0(void)
{
    sub_1401895e0(g_141766020, g_140fc6ead, g_1413fc708, 0, 0, 1);
    sub_1401895e0(g_1417660e0, g_140fc6ead, g_1413e0398, 0x40, 0, 1);
    sub_1401895e0(g_1417661a0, 0, g_1413e0380, 0x44, 0, 0);
}
}
