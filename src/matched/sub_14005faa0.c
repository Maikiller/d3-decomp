extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_1413e0398;
extern void *g_1413fc718;
extern void *g_1413e0380;
extern char g_14170c880[];
extern char g_140fc6ead[];
extern char g_14170c940[];
extern char g_14170ca00[];
void sub_14005faa0(void)
{
    sub_1401895e0(g_14170c880, g_140fc6ead, g_1413e0398, 0, 0, 1);
    sub_1401895e0(g_14170c940, g_140fc6ead, g_1413fc718, 4, 0, 1);
    sub_1401895e0(g_14170ca00, 0, g_1413e0380, 0x19c, 0, 0);
}
}
