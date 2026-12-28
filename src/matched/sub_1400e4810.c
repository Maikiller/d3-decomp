extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141405370;
extern void *g_1413e0398;
extern void *g_1413e0380;
extern char g_1417e5020[];
extern char g_140fc6ead[];
extern char g_1417e50e0[];
extern char g_1417e51a0[];
extern char g_1417e5260[];
extern char g_1417e5320[];
void sub_1400e4810(void)
{
    sub_1401895e0(g_1417e5020, g_140fc6ead, g_141405370, 0, 0, 1);
    sub_1401895e0(g_1417e50e0, g_140fc6ead, g_1413e0398, 8, 0, 1);
    sub_1401895e0(g_1417e51a0, g_140fc6ead, g_1413e0398, 0xc, 0, 1);
    sub_1401895e0(g_1417e5260, g_140fc6ead, g_1413e0398, 0x10, 0, 1);
    sub_1401895e0(g_1417e5320, 0, g_1413e0380, 0x14, 0, 0);
}
}
