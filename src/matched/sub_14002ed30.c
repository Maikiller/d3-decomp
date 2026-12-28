extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_1413e0398;
extern void *g_1413fc230;
extern void *g_1413e0380;
extern char g_141473fd0[];
extern char g_140fc6ead[];
extern char g_141474090[];
extern char g_141474150[];
extern char g_141474210[];
extern char g_1414742d0[];
extern char g_141474390[];
void sub_14002ed30(void)
{
    sub_1401895e0(g_141473fd0, g_140fc6ead, g_1413e0398, 0, 0, 1);
    sub_1401895e0(g_141474090, g_140fc6ead, g_1413fc230, 4, 0, 1);
    sub_1401895e0(g_141474150, g_140fc6ead, g_1413fc230, 8, 0, 1);
    sub_1401895e0(g_141474210, g_140fc6ead, g_1413e0398, 0xc, 0, 1);
    sub_1401895e0(g_1414742d0, g_140fc6ead, g_1413e0398, 0x10, 0, 1);
    sub_1401895e0(g_141474390, 0, g_1413e0380, 0x14, 0, 0);
}
}
