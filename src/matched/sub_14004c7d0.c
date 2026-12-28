extern "C" {
void sub_1401895e0(void *, const char *, void *, int, __int64, int);
extern void *g_1413e0398;
extern void *g_1413e03b8;
extern void *g_1413f63b0;
extern void *g_1413e0380;
extern char g_1416ccac0[];
extern char g_140fc6ead[];
extern char g_1416ccb80[];
extern char g_1416ccc40[];
extern char g_1416ccd00[];
extern char g_1416ccdc0[];
void sub_14004c7d0(void)
{
    sub_1401895e0(g_1416ccac0, g_140fc6ead, g_1413e0398, 0, 0, 1);
    sub_1401895e0(g_1416ccb80, g_140fc6ead, g_1413e0398, 0x10, 0, 1);
    sub_1401895e0(g_1416ccc40, g_140fc6ead, g_1413e03b8, 0x14, 0x3f800000, 1);
    sub_1401895e0(g_1416ccd00, g_140fc6ead, g_1413f63b0, 4, 0, 1);
    sub_1401895e0(g_1416ccdc0, 0, g_1413e0380, 0x18, 0, 0);
}
}
