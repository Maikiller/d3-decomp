typedef struct {
    char data[0xc0];
} Field;
extern "C" char g_140fc6ead[];
extern "C" void *g_141405370, *g_1413e0398, *g_1413e0380;
extern "C" void sub_1401895e0(void*, char*, void*, int, void*, int);
extern "C" char g_1417d6aa0[], g_1417d6c20[], g_1417d6ce0[];
extern "C" Field *sub_1401892e0(void*, char*, void*, int, void*, void*, size_t);
extern "C" void sub_1400ed380(void) {
    sub_1401895e0(g_1417d6aa0, g_140fc6ead, g_141405370, 0, 0, 1);
    char buf[0xc0];
    *(Field*)(g_1417d6aa0+0xc0) = *sub_1401892e0(buf, g_140fc6ead, g_1413e0398, 0x8, 0, 0, 0x7);
    sub_1401895e0(g_1417d6c20, g_140fc6ead, g_1413e0398, 0xc, 0, 1);
    sub_1401895e0(g_1417d6ce0, 0, g_1413e0380, 0x10, 0, 0);
}
