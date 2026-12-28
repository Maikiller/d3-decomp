extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141405370;
extern void *g_1413e0398;
extern void *g_1413e0380;
extern char g_141797740[];
extern char g_140fc6ead[];
extern char g_141797800[];
extern char g_1417978c0[];
extern char g_141797980[];
extern char g_141797a40[];
void sub_1400c3700(void)
{
    sub_1401895e0(g_141797740, g_140fc6ead, g_141405370, 0, 0, 1);
    sub_1401895e0(g_141797800, g_140fc6ead, g_1413e0398, 8, 0, 1);
    sub_1401895e0(g_1417978c0, g_140fc6ead, g_1413e0398, 0x10, 0, 1);
    sub_1401895e0(g_141797980, g_140fc6ead, g_1413e0398, 0xc, 0, 1);
    sub_1401895e0(g_141797a40, 0, g_1413e0380, 0x14, 0, 0);
}
}
