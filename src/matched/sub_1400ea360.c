extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141405370;
extern void *g_1413e0398;
extern void *g_1413e0380;
extern char g_1417e66a0[];
extern char g_140fc6ead[];
extern char g_1417e6760[];
extern char g_1417e6820[];
extern char g_1417e68e0[];
void sub_1400ea360(void)
{
    sub_1401895e0(g_1417e66a0, g_140fc6ead, g_141405370, 0, 0, 1);
    sub_1401895e0(g_1417e6760, g_140fc6ead, g_1413e0398, 8, 0, 1);
    sub_1401895e0(g_1417e6820, g_140fc6ead, g_1413e0398, 0xc, 0, 1);
    sub_1401895e0(g_1417e68e0, 0, g_1413e0380, 0x10, 0, 0);
}
}
