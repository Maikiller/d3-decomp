extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141405370;
extern void *g_1413e03a8;
extern void *g_1413e0398;
extern void *g_1413e0380;
extern char g_141765340[];
extern char g_140fc6ead[];
extern char g_141765400[];
extern char g_1417654c0[];
extern char g_141765580[];
void sub_14008d900(void)
{
    sub_1401895e0(g_141765340, g_140fc6ead, g_141405370, 0, 0, 1);
    sub_1401895e0(g_141765400, g_140fc6ead, g_1413e03a8, 8, 0, 1);
    sub_1401895e0(g_1417654c0, g_140fc6ead, g_1413e0398, 0x10, 0, 1);
    sub_1401895e0(g_141765580, 0, g_1413e0380, 0x18, 0, 0);
}
}
