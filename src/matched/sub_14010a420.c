extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_1413e0b60;
extern void *g_1413e0370;
extern void *g_1413e0380;
extern char g_1418609b0[];
extern char g_140fc6ead[];
extern char g_141860a70[];
extern char g_141860b30[];
void sub_14010a420(void)
{
    sub_1401895e0(g_1418609b0, g_140fc6ead, g_1413e0b60, 0, 0, 1);
    sub_1401895e0(g_141860a70, g_140fc6ead, g_1413e0370, 0x10, 0, 1);
    sub_1401895e0(g_141860b30, 0, g_1413e0380, 0x1c, 0, 0);
}
}
