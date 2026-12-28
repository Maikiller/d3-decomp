extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141405370;
extern void *g_1413e0398;
extern void *g_1413e0380;
extern char g_1417d70a0[];
extern char g_140fc6ead[];
extern char g_1417d7160[];
extern char g_1417d7220[];
extern char g_1417d72e0[];
void sub_1400ec6c0(void)
{
    sub_1401895e0(g_1417d70a0, g_140fc6ead, g_141405370, 0, 0, 1);
    sub_1401895e0(g_1417d7160, g_140fc6ead, g_1413e0398, 8, 0, 1);
    sub_1401895e0(g_1417d7220, g_140fc6ead, g_1413e0398, 0xc, 0, 1);
    sub_1401895e0(g_1417d72e0, 0, g_1413e0380, 0x10, 0, 0);
}
}
