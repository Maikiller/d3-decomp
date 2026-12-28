extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_1413e0398;
extern void *g_1413fc1f0;
extern void *g_1413e03b8;
extern void *g_1413e0380;
extern char g_141769930[];
extern char g_140fc6ead[];
extern char g_1417699f0[];
extern char g_141769ab0[];
extern char g_141769b70[];
extern char g_141769c30[];
extern char g_141769cf0[];
void sub_14008ff70(void)
{
    sub_1401895e0(g_141769930, g_140fc6ead, g_1413e0398, 0, 0, 1);
    sub_1401895e0(g_1417699f0, g_140fc6ead, g_1413fc1f0, 4, 0, 1);
    sub_1401895e0(g_141769ab0, g_140fc6ead, g_1413e0398, 8, 0, 1);
    sub_1401895e0(g_141769b70, g_140fc6ead, g_1413e0398, 0xc, 0, 1);
    sub_1401895e0(g_141769c30, g_140fc6ead, g_1413e03b8, 0x10, 0, 1);
    sub_1401895e0(g_141769cf0, 0, g_1413e0380, 0x14, 0, 0);
}
}
