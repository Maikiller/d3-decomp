extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141404688;
extern void *g_1413e03b8;
extern void *g_1413e0380;
extern char g_14167c410[];
extern char g_140fc6ead[];
extern char g_14167c4d0[];
extern char g_14167c590[];
void sub_140047ae0(void)
{
    sub_1401895e0(g_14167c410, g_140fc6ead, g_141404688, 0, 0, 1);
    sub_1401895e0(g_14167c4d0, g_140fc6ead, g_1413e03b8, 0xc, 0, 1);
    sub_1401895e0(g_14167c590, 0, g_1413e0380, 0x10, 0, 0);
}
}
