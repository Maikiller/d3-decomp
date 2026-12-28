extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141401d00;
extern void *g_141426470;
extern void *g_141400a20;
extern void *g_1413e0380;
extern char g_1417936c0[];
extern char g_140fc6ead[];
extern char g_141793780[];
extern char g_141793840[];
extern char g_141400c30[];
extern char g_141793900[];
void sub_1400c2b80(void)
{
    sub_1401895e0(g_1417936c0, g_140fc6ead, g_141401d00, 0, 0, 1);
    sub_1401895e0(g_141793780, g_140fc6ead, g_141426470, 8, 0, 1);
    sub_1401895e0(g_141793840, g_140fc6ead, g_141400a20, 0x24, g_141400c30, 1);
    sub_1401895e0(g_141793900, 0, g_1413e0380, 0x100, 0, 0);
}
}
