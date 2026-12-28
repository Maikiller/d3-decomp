extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_1413e0370;
extern void *g_1413e03c8;
extern void *g_1413e0398;
extern void *g_1413e0380;
extern char g_141709040[];
extern char g_140fc6ead[];
extern char g_141709100[];
extern char g_1417091c0[];
extern char g_141709280[];
extern char g_141709340[];
extern char g_141709400[];
void sub_14005dc30(void)
{
    sub_1401895e0(g_141709040, g_140fc6ead, g_1413e0370, 0, 0, 1);
    sub_1401895e0(g_141709100, g_140fc6ead, g_1413e0370, 0xc, 0, 1);
    sub_1401895e0(g_1417091c0, g_140fc6ead, g_1413e03c8, 0x18, 0, 1);
    sub_1401895e0(g_141709280, g_140fc6ead, g_1413e03c8, 0x1a, 0, 1);
    sub_1401895e0(g_141709340, g_140fc6ead, g_1413e0398, 0x1c, 0, 1);
    sub_1401895e0(g_141709400, 0, g_1413e0380, 0x20, 0, 0);
}
}
