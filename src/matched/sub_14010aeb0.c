extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_1414266c0;
extern void *g_1413e0398;
extern void *g_1413e0380;
extern char g_1418629f0[];
extern char g_140fc6ead[];
extern char g_141862ab0[];
extern char g_141862b70[];
extern char g_141862c30[];
void sub_14010aeb0(void)
{
    sub_1401895e0(g_1418629f0, g_140fc6ead, g_1414266c0, 0, 0, 1);
    sub_1401895e0(g_141862ab0, g_140fc6ead, g_1413e0398, 0x10, 0, 1);
    sub_1401895e0(g_141862b70, g_140fc6ead, g_1413e0398, 0x14, 0, 1);
    sub_1401895e0(g_141862c30, 0, g_1413e0380, 0x18, 0, 0);
}
}
