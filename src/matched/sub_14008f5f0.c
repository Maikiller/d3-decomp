struct Field { char data[0xc0]; };
extern void sub_1401895e0(void *, char *, void *, int, char *, int);
extern struct Field *sub_140733fd0(void *, char *, void *, int, char *, int, int, int);
extern void *g_141405370, *g_1413fc1f0, *g_1413e0398, *g_1413e0380;
extern char g_140fc6ead[], g_141768430[], g_1417685b0[], g_141768670[];
void sub_14008f5f0(void) {
    sub_1401895e0(g_141768430, g_140fc6ead, g_141405370, 0, 0, 1);
    char buf[0xc0];
    *(struct Field *)(g_141768430 + 0xc0) = *sub_140733fd0(buf, g_140fc6ead, g_1413fc1f0, 8, g_140fc6ead, 0x1f, 0, -1);
    sub_1401895e0(g_1417685b0, g_140fc6ead, g_1413e0398, 0xc, 0, 1);
    sub_1401895e0(g_141768670, 0, g_1413e0380, 0x10, 0, 0);}
