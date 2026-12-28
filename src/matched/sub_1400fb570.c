extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141405370;
extern void *g_1414093c8;
extern void *g_1413e0398;
extern void *g_1413e0380;
extern char g_1417eb9b0[];
extern char g_140fc6ead[];
extern char g_1417eba70[];
extern char g_1417ebb30[];
extern char g_1417ebbf0[];
void sub_1400fb570(void)
{
    sub_1401895e0(g_1417eb9b0, g_140fc6ead, g_141405370, 0, 0, 1);
    sub_1401895e0(g_1417eba70, g_140fc6ead, g_1414093c8, 8, 0, 1);
    sub_1401895e0(g_1417ebb30, g_140fc6ead, g_1413e0398, 0x18, 0, 1);
    sub_1401895e0(g_1417ebbf0, 0, g_1413e0380, 0x1c, 0, 0);
}
}
