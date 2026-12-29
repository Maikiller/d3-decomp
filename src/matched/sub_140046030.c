typedef struct { char data[0xc0]; } Field;
extern char g_140fc6ead;
extern Field g_141491b90, g_141491c50, g_141491d10;
extern void *g_1413eae68, *g_1413e0380;
extern Field *sub_1401893b0(Field *, char *, int, char *, int, int, int);
extern void sub_1401895e0(Field *, char *, void *, int, void *, int);

void sub_140046030(void) {
    Field temp;
    g_141491b90 = *sub_1401893b0(&temp, &g_140fc6ead, 0, &g_140fc6ead, 0x801, 0x200, -1);
    sub_1401895e0(&g_141491c50, &g_140fc6ead, g_1413eae68, 0x200, 0, 1);
    sub_1401895e0(&g_141491d10, 0, g_1413e0380, 0x260, 0, 0);
}
