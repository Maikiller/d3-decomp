extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141405370;
extern void *g_1413e0398;
extern void *g_1413fc1f0;
extern void *g_1413e0380;
extern char g_1418059d0[];
extern char g_140fc6ead[];
extern char g_141805a90[];
extern char g_141805b50[];
extern char g_141805c10[];
extern char g_141805cd0[];
void sub_140106f80(void)
{
    sub_1401895e0(g_1418059d0, g_140fc6ead, g_141405370, 0, 0, 1);
    sub_1401895e0(g_141805a90, g_140fc6ead, g_1413e0398, 8, 0, 1);
    sub_1401895e0(g_141805b50, g_140fc6ead, g_1413e0398, 0xc, 0, 1);
    sub_1401895e0(g_141805c10, g_140fc6ead, g_1413fc1f0, 0x10, 0, 1);
    sub_1401895e0(g_141805cd0, 0, g_1413e0380, 0x14, 0, 0);
}
}
