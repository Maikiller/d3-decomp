extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141405370;
extern void *g_1413fc1f0;
extern void *g_1413e0398;
extern void *g_1413e0380;
extern char g_141806d50[];
extern char g_140fc6ead[];
extern char g_141806e10[];
extern char g_141806ed0[];
extern char g_141806f90[];
extern char g_141807050[];
void sub_140106970(void)
{
    sub_1401895e0(g_141806d50, g_140fc6ead, g_141405370, 0, 0, 1);
    sub_1401895e0(g_141806e10, g_140fc6ead, g_1413fc1f0, 8, 0, 1);
    sub_1401895e0(g_141806ed0, g_140fc6ead, g_1413e0398, 0xc, 0, 1);
    sub_1401895e0(g_141806f90, g_140fc6ead, g_1413e0398, 0x10, 0, 1);
    sub_1401895e0(g_141807050, 0, g_1413e0380, 0x14, 0, 0);
}
}
