extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_1413e0370;
extern void *g_1413e03b8;
extern void *g_1413e0380;
extern char g_141865bc0[];
extern char g_140fc6ead[];
extern char g_141865c80[];
extern char g_141865d40[];
extern char g_141865e00[];
void sub_14010b970(void)
{
    sub_1401895e0(g_141865bc0, g_140fc6ead, g_1413e0370, 0, 0, 1);
    sub_1401895e0(g_141865c80, g_140fc6ead, g_1413e03b8, 0xc, 0, 1);
    sub_1401895e0(g_141865d40, g_140fc6ead, g_1413e03b8, 0x10, 0, 1);
    sub_1401895e0(g_141865e00, 0, g_1413e0380, 0x14, 0, 0);
}
}
