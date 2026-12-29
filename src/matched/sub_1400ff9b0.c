typedef struct { char data[0xc0]; } Desc;
extern void sub_1401895e0(Desc *, const char *, void *, int, void *, int);
extern Desc *sub_1401893b0(Desc *, const char *, int, const char *, int, int, int);
extern Desc g_1417f7eb0, g_1417f7f70;
extern void *g_1413e0380;
extern char g_140fc6ead[];
void sub_1400ff9b0(void) {
    Desc tmp;
    g_1417f7eb0 = *sub_1401893b0(&tmp, g_140fc6ead, 0, g_140fc6ead, 1, 0x80, -1);
    sub_1401895e0(&g_1417f7f70, 0, g_1413e0380, 0x80, 0, 0);
}
