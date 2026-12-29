typedef struct {
    char data[0xc0];
} Field;
extern "C" char g_140fc6ead[];
extern "C" void *g_141405370, *g_1413e0398, *g_1413e0380;
extern "C" void sub_1401895e0(void*, char*, void*, int, void*, int);
extern "C" char g_141713280[], g_141713340[], g_1417134c0[];
extern "C" Field *sub_1401893b0(void*, char*, int, char*, int, int, int);
extern "C" void sub_140063440(void) {
    sub_1401895e0(g_141713280, g_140fc6ead, g_141405370, 0, 0, 1);
    sub_1401895e0(g_141713340, g_140fc6ead, g_1413e0398, 0x8, 0, 1);
    char buf[0xc0];
    *(Field*)(g_141713280+0x180) = *sub_1401893b0(buf, g_140fc6ead, 0xc, g_140fc6ead, 1, 0x35, 0xffffffff);
    sub_1401895e0(g_1417134c0, 0, g_1413e0380, 0x44, 0, 0);
}
