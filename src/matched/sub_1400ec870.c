extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141405370;
extern void *g_1413e03a8;
extern void *g_1413e0380;
extern char g_1417e8020[];
extern char g_140fc6ead[];
extern char g_1417e80e0[];
extern char g_1417e81a0[];
extern char g_1417e8260[];
void sub_1400ec870(void)
{
    sub_1401895e0(g_1417e8020, g_140fc6ead, g_141405370, 0, 0, 1);
    sub_1401895e0(g_1417e80e0, g_140fc6ead, g_1413e03a8, 8, 0, 1);
    sub_1401895e0(g_1417e81a0, g_140fc6ead, g_1413e03a8, 0x10, 0, 1);
    sub_1401895e0(g_1417e8260, 0, g_1413e0380, 0x18, 0, 0);
}
}
