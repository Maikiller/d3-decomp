typedef struct { char data[0xc0]; } Field;
void sub_1401895e0(void *, const char *, void *, int, void *, int);
Field *sub_1401892e0(void *, const char *, void *, int, void *, void *, __int64);
extern void *g_141405370, *g_1413e03d8, *g_1413e0398, *g_1413e03b8, *g_1413e0380;
extern char g_140fc6ead[], g_1417e12a0[], g_1417e1360[], g_1417e14e0[], g_1417e15a0[];
void sub_1400e5ad0(void) {
    char temp[0xc0];
    sub_1401895e0(g_1417e12a0, g_140fc6ead, g_141405370, 0, 0, 1);
    sub_1401895e0(g_1417e1360, g_140fc6ead, g_1413e03d8, 8, 0, 1);
    *(Field *)(g_1417e12a0 + 0x180) = *sub_1401892e0(temp, g_140fc6ead, g_1413e0398, 0xc, 0, 0, 1);
    sub_1401895e0(g_1417e14e0, g_140fc6ead, g_1413e03b8, 0x10, 0, 1);
    sub_1401895e0(g_1417e15a0, 0, g_1413e0380, 0x14, 0, 0);
}
