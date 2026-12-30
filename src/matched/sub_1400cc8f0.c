struct Field { char data[0xc0]; };
extern "C" void sub_1401895e0(void *, char *, void *, int, char *, int);
extern "C" Field *sub_140733fd0(void *, char *, void *, int, char *, int, int, int);
extern void *g_1413fc1f0, *g_1413e0398, *g_1413e0380;
extern char g_140fc6ead[], g_1417a6780[], g_1417a6840[], g_1417a6900[], g_1417a69c0[], g_1417a6a80[];
void sub_1400cc8f0() {
    char buf[0xc0];
    *(Field *)g_1417a6780 = *sub_140733fd0(buf, g_140fc6ead, g_1413fc1f0, 0, g_140fc6ead, 0x1d, 0x100, -1);
    sub_1401895e0(g_1417a6840, g_140fc6ead, g_1413e0398, 0x4, 0, 1);
    sub_1401895e0(g_1417a6900, g_140fc6ead, g_1413e0398, 0x8, 0, 1);
    sub_1401895e0(g_1417a69c0, g_140fc6ead, g_1413e0398, 0xc, 0, 1);
    sub_1401895e0(g_1417a6a80, 0, g_1413e0380, 0x10, 0, 0);
}
