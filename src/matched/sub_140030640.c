extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_1413e0398;
extern void *g_1413e03b8;
extern void *g_1413e0380;
extern char g_141478060[];
extern char g_140fc6ead[];
extern char g_141478120[];
extern char g_1414781e0[];
extern char g_1414782a0[];
extern char g_141478360[];
extern char g_141478420[];
extern char g_1414784e0[];
void sub_140030640(void)
{
    sub_1401895e0(g_141478060, g_140fc6ead, g_1413e0398, 0, 0, 1);
    sub_1401895e0(g_141478120, g_140fc6ead, g_1413e0398, 4, 0, 1);
    sub_1401895e0(g_1414781e0, g_140fc6ead, g_1413e03b8, 8, 0, 1);
    sub_1401895e0(g_1414782a0, g_140fc6ead, g_1413e03b8, 0xc, 0, 0x800);
    sub_1401895e0(g_141478360, g_140fc6ead, g_1413e03b8, 0x10, 0, 0x800);
    sub_1401895e0(g_141478420, g_140fc6ead, g_1413e03b8, 0x14, 0, 1);
    sub_1401895e0(g_1414784e0, 0, g_1413e0380, 0x18, 0, 0);
}
}
