struct Field { char data[0xc0]; };
extern "C" void sub_1401895e0(void *, char *, void *, int, char *, int);
extern "C" Field *sub_140733fd0(void *, char *, void *, int, char *, int, int, int);
extern void *g_1413fc1f0, *g_1413e0398, *g_1413e0380;
extern char g_140fc6ead[], g_1417f6e30[], g_1417f6ef0[], g_1417f6fb0[], g_1417f7070[], g_1417f7130[];
void sub_140100130() {
    char buf[0xc0];
    *(Field *)g_1417f6e30 = *sub_140733fd0(buf, g_140fc6ead, g_1413fc1f0, 0, g_140fc6ead, 0x1f, 0x200, -1);
    sub_1401895e0(g_1417f6ef0, g_140fc6ead, g_1413e0398, 0x4, 0, 1);
    sub_1401895e0(g_1417f6fb0, g_140fc6ead, g_1413e0398, 0x8, 0, 1);
    sub_1401895e0(g_1417f7070, g_140fc6ead, g_1413e0398, 0xc, 0, 1);
    sub_1401895e0(g_1417f7130, 0, g_1413e0380, 0x10, 0, 0);
}
