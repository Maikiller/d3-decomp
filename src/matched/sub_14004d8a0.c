extern "C" {
void sub_1401895e0(void *, const char *, void *, int, __int64, int);
extern void *g_1413e0398;
extern void *g_1413e03b8;
extern void *g_1413e0380;
extern char g_1416cf120[];
extern char g_140fc6ead[];
extern char g_1416cf1e0[];
extern char g_1416cf2a0[];
extern char g_1416cf360[];
void sub_14004d8a0(void)
{
    sub_1401895e0(g_1416cf120, g_140fc6ead, g_1413e0398, 0, 0, 1);
    sub_1401895e0(g_1416cf1e0, g_140fc6ead, g_1413e03b8, 4, 0, 1);
    sub_1401895e0(g_1416cf2a0, g_140fc6ead, g_1413e03b8, 8, 0x3f800000, 1);
    sub_1401895e0(g_1416cf360, 0, g_1413e0380, 0xc, 0, 0);
}
}
