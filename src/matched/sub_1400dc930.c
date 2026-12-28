extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141405370;
extern void *g_1413e0398;
extern void *g_1413e0380;
extern char g_1417b8b50[];
extern char g_140fc6ead[];
extern char g_1417b8c10[];
extern char g_1417b8cd0[];
extern char g_1417b8d90[];
extern char g_1417b8e50[];
void sub_1400dc930(void)
{
    sub_1401895e0(g_1417b8b50, g_140fc6ead, g_141405370, 0, 0, 1);
    sub_1401895e0(g_1417b8c10, g_140fc6ead, g_1413e0398, 8, 0, 1);
    sub_1401895e0(g_1417b8cd0, g_140fc6ead, g_1413e0398, 0xc, 0, 1);
    sub_1401895e0(g_1417b8d90, g_140fc6ead, g_1413e0398, 0x10, 0, 1);
    sub_1401895e0(g_1417b8e50, 0, g_1413e0380, 0x14, 0, 0);
}
}
