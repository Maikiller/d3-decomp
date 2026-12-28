extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141405370;
extern void *g_1413e03b0;
extern void *g_1413e0380;
extern char g_1417c4e60[];
extern char g_140fc6ead[];
extern char g_1417c4f20[];
extern char g_1417c4fe0[];
void sub_1400e5600(void)
{
    sub_1401895e0(g_1417c4e60, g_140fc6ead, g_141405370, 0, 0, 1);
    sub_1401895e0(g_1417c4f20, g_140fc6ead, g_1413e03b0, 8, 0, 1);
    sub_1401895e0(g_1417c4fe0, 0, g_1413e0380, 0xc, 0, 0);
}
}
