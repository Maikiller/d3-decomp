extern "C" {
void sub_1401895e0(void *, const char *, void *, int, __int64, int);
extern void *g_1413e0b60;
extern void *g_1413e0370;
extern void *g_1413e03b8;
extern void *g_1413e0380;
extern char g_141860bf0[];
extern char g_140fc6ead[];
extern char g_141860cb0[];
extern char g_141860d70[];
extern char g_141860e30[];
void sub_14010a360(void)
{
    sub_1401895e0(g_141860bf0, g_140fc6ead, g_1413e0b60, 0, 0, 1);
    sub_1401895e0(g_141860cb0, g_140fc6ead, g_1413e0370, 0x10, 0, 1);
    sub_1401895e0(g_141860d70, g_140fc6ead, g_1413e03b8, 0x1c, 0x3f800000, 1);
    sub_1401895e0(g_141860e30, 0, g_1413e0380, 0x20, 0, 0);
}
}
