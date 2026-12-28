extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141405370;
extern void *g_1413e0398;
extern void *g_1413fc1f0;
extern void *g_1413e0380;
extern char g_1417e3520[];
extern char g_140fc6ead[];
extern char g_1417e35e0[];
extern char g_1417e36a0[];
extern char g_1417e3760[];
void sub_1400e9300(void)
{
    sub_1401895e0(g_1417e3520, g_140fc6ead, g_141405370, 0, 0, 1);
    sub_1401895e0(g_1417e35e0, g_140fc6ead, g_1413e0398, 8, 0, 1);
    sub_1401895e0(g_1417e36a0, g_140fc6ead, g_1413fc1f0, 0xc, 0, 1);
    sub_1401895e0(g_1417e3760, 0, g_1413e0380, 0x10, 0, 0);
}
}
