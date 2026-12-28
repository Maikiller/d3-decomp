extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141405370;
extern void *g_1413e0398;
extern void *g_1413fcdc0;
extern void *g_1413e0380;
extern char g_14170e980[];
extern char g_140fc6ead[];
extern char g_14170ea40[];
extern char g_14170eb00[];
extern char g_14170ebc0[];
void sub_140060bc0(void)
{
    sub_1401895e0(g_14170e980, g_140fc6ead, g_141405370, 0, 0, 1);
    sub_1401895e0(g_14170ea40, g_140fc6ead, g_1413e0398, 8, 0, 1);
    sub_1401895e0(g_14170eb00, g_140fc6ead, g_1413fcdc0, 0xc, 0, 1);
    sub_1401895e0(g_14170ebc0, 0, g_1413e0380, 0x9c, 0, 0);
}
}
