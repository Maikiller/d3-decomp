extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141405370;
extern void *g_1413e03a8;
extern void *g_1413e0380;
extern char g_1417c6060[];
extern char g_140fc6ead[];
extern char g_1417c6120[];
extern char g_1417c61e0[];
void sub_1400e9480(void)
{
    sub_1401895e0(g_1417c6060, g_140fc6ead, g_141405370, 0, 0, 1);
    sub_1401895e0(g_1417c6120, g_140fc6ead, g_1413e03a8, 8, 0, 1);
    sub_1401895e0(g_1417c61e0, 0, g_1413e0380, 0x10, 0, 0);
}
}
