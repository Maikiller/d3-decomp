extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_1413e03b8;
extern void *g_1413e0380;
extern char g_1416d9630[];
extern char g_140fc6ead[];
extern char g_1416d96f0[];
extern char g_1416d97b0[];
extern char g_1416d9870[];
extern char g_1416d9930[];
void sub_140053f20(void)
{
    sub_1401895e0(g_1416d9630, g_140fc6ead, g_1413e03b8, 0, 0, 0);
    sub_1401895e0(g_1416d96f0, g_140fc6ead, g_1413e03b8, 4, 0, 0);
    sub_1401895e0(g_1416d97b0, g_140fc6ead, g_1413e03b8, 8, 0, 0);
    sub_1401895e0(g_1416d9870, g_140fc6ead, g_1413e03b8, 0xc, 0, 0);
    sub_1401895e0(g_1416d9930, 0, g_1413e0380, 0x10, 0, 0);
}
}
