struct Field { char data[0xc0]; };
extern "C" const char g_140fc6ead[];
extern "C" void *g_1413fc1f0;
extern "C" void *g_1413e0398;
extern "C" void *g_1413e0380;
extern "C" Field g_1417831a0;
extern "C" Field g_141783260;
extern "C" Field g_141783320;
extern "C" Field g_1417833e0;
extern "C" Field *sub_140733fd0(void *, const char *, void *, int, const char *, int, int, int);
extern "C" void sub_1401895e0(Field *, const char *, void *, int, void *, int);
extern "C" void sub_1400bc6a0(void)
{
    char buf[0xc0];
    g_1417831a0 = *sub_140733fd0(buf, g_140fc6ead, g_1413fc1f0, 0, g_140fc6ead, 0x2c, 0, -1);
    sub_1401895e0(&g_141783260, g_140fc6ead, g_1413e0398, 4, 0, 1);
    sub_1401895e0(&g_141783320, g_140fc6ead, g_1413e0398, 8, 0, 1);
    sub_1401895e0(&g_1417833e0, 0, g_1413e0380, 0x10, 0, 0);
}
