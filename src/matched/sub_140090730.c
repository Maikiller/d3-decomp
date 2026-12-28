extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_1413fc1f0;
extern void *g_1413e03b8;
extern void *g_1413e0398;
extern void *g_1413e0380;
extern char g_14176a530[];
extern char g_140fc6ead[];
extern char g_14176a5f0[];
extern char g_14176a6b0[];
extern char g_14176a770[];
void sub_140090730(void)
{
    sub_1401895e0(g_14176a530, g_140fc6ead, g_1413fc1f0, 0, 0, 1);
    sub_1401895e0(g_14176a5f0, g_140fc6ead, g_1413e03b8, 4, 0, 1);
    sub_1401895e0(g_14176a6b0, g_140fc6ead, g_1413e0398, 8, 0, 1);
    sub_1401895e0(g_14176a770, 0, g_1413e0380, 0xc, 0, 0);
}
}
