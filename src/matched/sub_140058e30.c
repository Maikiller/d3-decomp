extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141405370;
extern void *g_1413f8c00;
extern void *g_1413e0380;
extern char g_1416f4930[];
extern char g_140fc6ead[];
extern char g_1416f49f0[];
extern char g_1416f4ab0[];
void sub_140058e30(void)
{
    sub_1401895e0(g_1416f4930, g_140fc6ead, g_141405370, 0, 0, 1);
    sub_1401895e0(g_1416f49f0, g_140fc6ead, g_1413f8c00, 8, 0, 1);
    sub_1401895e0(g_1416f4ab0, 0, g_1413e0380, 0x18, 0, 0);
}
}
