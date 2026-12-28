extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_1413e0398;
extern void *g_1413fc208;
extern void *g_1413e03b8;
extern void *g_1413f6428;
extern void *g_1413e0380;
extern char g_1418715c0[];
extern char g_140fc6ead[];
extern char g_141871680[];
extern char g_141871740[];
extern char g_141871800[];
extern char g_1418718c0[];
extern char g_141871980[];
extern char g_141871a40[];
extern char g_1416cfed0[];
extern char g_141871b00[];
extern char g_141871bc0[];
void sub_14010cae0(void)
{
    sub_1401895e0(g_1418715c0, g_140fc6ead, g_1413e0398, 0xc, 0, 0x80001);
    sub_1401895e0(g_141871680, g_140fc6ead, g_1413fc208, 0x10, 0, 1);
    sub_1401895e0(g_141871740, g_140fc6ead, g_1413fc208, 0x14, 0, 1);
    sub_1401895e0(g_141871800, g_140fc6ead, g_1413e03b8, 0x18, 0, 1);
    sub_1401895e0(g_1418718c0, g_140fc6ead, g_1413e03b8, 0x1c, 0, 1);
    sub_1401895e0(g_141871980, g_140fc6ead, g_1413e03b8, 0x20, 0, 1);
    sub_1401895e0(g_141871a40, g_140fc6ead, g_1413f6428, 0x28, g_1416cfed0, 1);
    sub_1401895e0(g_141871b00, g_140fc6ead, g_1413f6428, 0x58, g_1416cfed0, 1);
    sub_1401895e0(g_141871bc0, 0, g_1413e0380, 0x88, 0, 0);
}
}
