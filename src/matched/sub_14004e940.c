extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_1413e0398;
extern void *g_1413e03b8;
extern void *g_1413f63b0;
extern void *g_1413e0380;
extern char g_1416cf450[];
extern char g_140fc6ead[];
extern char g_1416cf510[];
extern char g_1416cf5d0[];
extern char g_1416cf690[];
extern char g_1416cf750[];
extern char g_1413f64f8[];
extern char g_1416cf810[];
void sub_14004e940(void)
{
    sub_1401895e0(g_1416cf450, g_140fc6ead, g_1413e0398, 0, 0, 1);
    sub_1401895e0(g_1416cf510, g_140fc6ead, g_1413e03b8, 4, 0, 1);
    sub_1401895e0(g_1416cf5d0, g_140fc6ead, g_1413e03b8, 8, 0, 1);
    sub_1401895e0(g_1416cf690, g_140fc6ead, g_1413e0398, 0xc, 0, 1);
    sub_1401895e0(g_1416cf750, g_140fc6ead, g_1413f63b0, 0x10, g_1413f64f8, 1);
    sub_1401895e0(g_1416cf810, 0, g_1413e0380, 0x1c, 0, 0);
}
}
