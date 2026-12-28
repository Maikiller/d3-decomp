extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141405370;
extern void *g_1413e0398;
extern void *g_1413fd298;
extern void *g_1413e0380;
extern char g_141712ec0[];
extern char g_140fc6ead[];
extern char g_141712f80[];
extern char g_141713040[];
extern char g_141713100[];
extern char g_1417131c0[];
void sub_140063350(void)
{
    sub_1401895e0(g_141712ec0, g_140fc6ead, g_141405370, 0, 0, 1);
    sub_1401895e0(g_141712f80, g_140fc6ead, g_1413e0398, 8, 0, 1);
    sub_1401895e0(g_141713040, g_140fc6ead, g_1413e0398, 0xc, 0, 1);
    sub_1401895e0(g_141713100, g_140fc6ead, g_1413fd298, 0x10, 0, 1);
    sub_1401895e0(g_1417131c0, 0, g_1413e0380, 0x40, 0, 0);
}
}
