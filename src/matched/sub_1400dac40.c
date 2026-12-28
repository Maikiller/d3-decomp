extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_1413e03b8;
extern void *g_1413e0398;
extern void *g_1413e0380;
extern char g_1417b05c0[];
extern char g_140fc6ead[];
extern char g_1417b0680[];
extern char g_1417b0740[];
extern char g_1417b0800[];
extern char g_1417b08c0[];
void sub_1400dac40(void)
{
    sub_1401895e0(g_1417b05c0, g_140fc6ead, g_1413e03b8, 0, 0, 1);
    sub_1401895e0(g_1417b0680, g_140fc6ead, g_1413e03b8, 4, 0, 1);
    sub_1401895e0(g_1417b0740, g_140fc6ead, g_1413e0398, 8, 0, 1);
    sub_1401895e0(g_1417b0800, g_140fc6ead, g_1413e03b8, 0xc, 0, 1);
    sub_1401895e0(g_1417b08c0, 0, g_1413e0380, 0x10, 0, 0);
}
}
