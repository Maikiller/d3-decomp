extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141405370;
extern void *g_1413e03a8;
extern void *g_1413e0380;
extern char g_1417e8320[];
extern char g_140fc6ead[];
extern char g_1417e83e0[];
extern char g_1417e84a0[];
extern char g_1417e8560[];
extern char g_1417e8620[];
void sub_1400ec780(void)
{
    sub_1401895e0(g_1417e8320, g_140fc6ead, g_141405370, 0, 0, 1);
    sub_1401895e0(g_1417e83e0, g_140fc6ead, g_1413e03a8, 8, 0, 1);
    sub_1401895e0(g_1417e84a0, g_140fc6ead, g_1413e03a8, 0x10, 0, 1);
    sub_1401895e0(g_1417e8560, g_140fc6ead, g_1413e03a8, 0x18, 0, 1);
    sub_1401895e0(g_1417e8620, 0, g_1413e0380, 0x20, 0, 0);
}
}
