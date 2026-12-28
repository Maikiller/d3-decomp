extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141405370;
extern void *g_1413f9698;
extern void *g_1413e0380;
extern char g_1416f7da0[];
extern char g_140fc6ead[];
extern char g_1416f7e60[];
extern char g_1416f7f20[];
void sub_140059ef0(void)
{
    sub_1401895e0(g_1416f7da0, g_140fc6ead, g_141405370, 0, 0, 1);
    sub_1401895e0(g_1416f7e60, g_140fc6ead, g_1413f9698, 8, 0, 1);
    sub_1401895e0(g_1416f7f20, 0, g_1413e0380, 0xd8, 0, 0);
}
}
