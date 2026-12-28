extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_1413e0398;
extern void *g_1413e0b68;
extern void *g_1413e0380;
extern char g_1417bfe40[];
extern char g_140fc6ead[];
extern char g_1417bff00[];
extern char g_1417bffc0[];
void sub_1400e23a0(void)
{
    sub_1401895e0(g_1417bfe40, g_140fc6ead, g_1413e0398, 0, 0, 1);
    sub_1401895e0(g_1417bff00, g_140fc6ead, g_1413e0b68, 4, 0, 1);
    sub_1401895e0(g_1417bffc0, 0, g_1413e0380, 0xc, 0, 0);
}
}
