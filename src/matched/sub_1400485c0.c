extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_1413e0398;
extern void *g_1413e0380;
extern char g_1416c7470[];
extern char g_140fc6ead[];
extern char g_1416c7530[];
extern char g_1416c75f0[];
extern char g_1416c76b0[];
extern char g_1416c7770[];
void sub_1400485c0(void)
{
    sub_1401895e0(g_1416c7470, g_140fc6ead, g_1413e0398, 0, 0, 0);
    sub_1401895e0(g_1416c7530, g_140fc6ead, g_1413e0398, 4, 0, 0);
    sub_1401895e0(g_1416c75f0, g_140fc6ead, g_1413e0398, 8, 0, 1);
    sub_1401895e0(g_1416c76b0, g_140fc6ead, g_1413e0398, 0xc, 0, 1);
    sub_1401895e0(g_1416c7770, 0, g_1413e0380, 0x10, 0, 0);
}
}
