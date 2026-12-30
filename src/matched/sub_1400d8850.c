struct Field { char data[0xc0]; };
extern void sub_1401895e0(void *, char *, void *, int, char *, int);
extern struct Field *sub_140733fd0(void *, char *, void *, int, char *, int, int, int);
extern void *g_1413e03b8, *g_1413fc220, *g_1413e0398, *g_1413e0380;
extern char g_140fc6ead[], g_1417b0080[], g_1417b0200[], g_1417b02c0[];
void sub_1400d8850(void) {
    sub_1401895e0(g_1417b0080, g_140fc6ead, g_1413e03b8, 0, 0, 1);
    char buf[0xc0];
    *(struct Field *)(g_1417b0080 + 0xc0) = *sub_140733fd0(buf, g_140fc6ead, g_1413fc220, 4, g_140fc6ead, 0x2, 0, -1);
    sub_1401895e0(g_1417b0200, g_140fc6ead, g_1413e0398, 0x8, 0, 1);
    sub_1401895e0(g_1417b02c0, 0, g_1413e0380, 0xc, 0, 0);}
