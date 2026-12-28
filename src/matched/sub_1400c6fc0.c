extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141405370;
extern void *g_1413e03a0;
extern void *g_1413e0370;
extern void *g_1413e0380;
extern char g_14179f340[];
extern char g_140fc6ead[];
extern char g_14179f400[];
extern char g_14179f4c0[];
extern char g_14179f580[];
extern char g_14179f640[];
void sub_1400c6fc0(void)
{
    sub_1401895e0(g_14179f340, g_140fc6ead, g_141405370, 0, 0, 1);
    sub_1401895e0(g_14179f400, g_140fc6ead, g_1413e03a0, 8, 0, 1);
    sub_1401895e0(g_14179f4c0, g_140fc6ead, g_1413e0370, 0xc, 0, 1);
    sub_1401895e0(g_14179f580, g_140fc6ead, g_1413e0370, 0x18, 0, 1);
    sub_1401895e0(g_14179f640, 0, g_1413e0380, 0x24, 0, 0);
}
}
