extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141405370;
extern void *g_1413e0398;
extern void *g_141405368;
extern void *g_1413e0380;
extern char g_1417d18e0[];
extern char g_140fc6ead[];
extern char g_1417d19a0[];
extern char g_1417d1a60[];
extern char g_1417d1b20[];
void sub_1400e9ac0(void)
{
    sub_1401895e0(g_1417d18e0, g_140fc6ead, g_141405370, 0, 0, 1);
    sub_1401895e0(g_1417d19a0, g_140fc6ead, g_1413e0398, 8, 0, 1);
    sub_1401895e0(g_1417d1a60, g_140fc6ead, g_141405368, 0xc, 0, 1);
    sub_1401895e0(g_1417d1b20, 0, g_1413e0380, 0x1c, 0, 0);
}
}
