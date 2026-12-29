typedef struct { char data[0xc0]; } Desc;
extern void sub_1401895e0(Desc *, const char *, void *, int, void *, int);
extern Desc *sub_1401893b0(Desc *, const char *, int, const char *, int, int, int);
extern Desc g_1417f8030, g_1417f80f0;
extern void *g_1413e0380;
extern char g_140fc6ead[];
void sub_140100020(void) {
    Desc tmp;
    g_1417f8030 = *sub_1401893b0(&tmp, g_140fc6ead, 0, g_140fc6ead, 1, 0x80, -1);
    sub_1401895e0(&g_1417f80f0, 0, g_1413e0380, 0x80, 0, 0);
}
