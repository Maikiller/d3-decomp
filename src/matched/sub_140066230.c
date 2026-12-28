extern "C" {
void sub_1401895e0(void *, const char *, void *, int, __int64, int);
extern void *g_1413e0398;
extern void *g_1413e03b8;
extern void *g_1413e0380;
extern char g_14175c310[];
extern char g_140fc6ead[];
extern char g_14175c3d0[];
extern char g_14175c490[];
void sub_140066230(void)
{
    sub_1401895e0(g_14175c310, g_140fc6ead, g_1413e0398, 0, 1, 1);
    sub_1401895e0(g_14175c3d0, g_140fc6ead, g_1413e03b8, 4, 0x3f800000, 1);
    sub_1401895e0(g_14175c490, 0, g_1413e0380, 8, 0, 0);
}
}
