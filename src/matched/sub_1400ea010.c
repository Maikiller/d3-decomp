extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141405370;
extern void *g_1413e0398;
extern void *g_1413e03a8;
extern void *g_141405368;
extern void *g_1413e0380;
extern char g_1417d24e0[];
extern char g_140fc6ead[];
extern char g_1417d25a0[];
extern char g_1417d2660[];
extern char g_1417d2720[];
extern char g_1417d27e0[];
void sub_1400ea010(void)
{
    sub_1401895e0(g_1417d24e0, g_140fc6ead, g_141405370, 0, 0, 1);
    sub_1401895e0(g_1417d25a0, g_140fc6ead, g_1413e0398, 8, 0, 1);
    sub_1401895e0(g_1417d2660, g_140fc6ead, g_1413e03a8, 0x10, 0, 1);
    sub_1401895e0(g_1417d2720, g_140fc6ead, g_141405368, 0x18, 0, 1);
    sub_1401895e0(g_1417d27e0, 0, g_1413e0380, 0x28, 0, 0);
}
}
