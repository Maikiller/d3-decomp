typedef struct { char data[0xc0]; } Desc;
extern void sub_1401895e0(Desc *, const char *, void *, int, void *, int);
extern Desc *sub_140189770(Desc *, const char *, void *, int, int, int);
extern Desc g_1417ab0f0[4], g_1417ab1b0, g_1417ab330;
extern void *g_1413e0398, *g_1413e02c0, *g_141403758, *g_1413e0380;
extern char g_140fc6ead[];
void sub_1400d6f00(void) {
    Desc tmp;
    sub_1401895e0(g_1417ab0f0, g_140fc6ead, g_1413e0398, 0, 0, 1);
    sub_1401895e0(&g_1417ab1b0, g_140fc6ead, g_1413e02c0, 0x10, 0, 0);
    g_1417ab0f0[2] = *sub_140189770(&tmp, g_140fc6ead, g_141403758, 8, 0x21, 8);
    sub_1401895e0(&g_1417ab330, 0, g_1413e0380, 0x18, 0, 0);
}
