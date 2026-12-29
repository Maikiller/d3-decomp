typedef struct { char data[0xc0]; } Field;
extern char g_140fc6ead;
extern Field g_141783860, g_141783920, g_1417839e0;
extern void *g_1413e0398, *g_1413e0380;
extern Field *sub_1401893b0(Field *, char *, int, char *, int, int, int);
extern void sub_1401895e0(Field *, char *, void *, int, void *, int);

void sub_1400bc560(void) {
    Field temp;
    g_141783860 = *sub_1401893b0(&temp, &g_140fc6ead, 0, &g_140fc6ead, 0x1, 0x40, -1);
    sub_1401895e0(&g_141783920, &g_140fc6ead, g_1413e0398, 0x40, 0, 1);
    sub_1401895e0(&g_1417839e0, 0, g_1413e0380, 0x44, 0, 0);
}
