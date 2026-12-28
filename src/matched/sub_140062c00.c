extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141405370;
extern void *g_1413e0398;
extern void *g_1413e0380;
extern char g_141710dc0[];
extern char g_140fc6ead[];
extern char g_141710e80[];
extern char g_141710f40[];
extern char g_141711000[];
void sub_140062c00(void)
{
    sub_1401895e0(g_141710dc0, g_140fc6ead, g_141405370, 0, 0, 1);
    sub_1401895e0(g_141710e80, g_140fc6ead, g_1413e0398, 8, 0, 1);
    sub_1401895e0(g_141710f40, g_140fc6ead, g_1413e0398, 0xc, 0, 1);
    sub_1401895e0(g_141711000, 0, g_1413e0380, 0x10, 0, 0);
}
}
