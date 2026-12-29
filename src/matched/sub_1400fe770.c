struct Field { char data[0xc0]; };
extern "C" const char g_140fc6ead[];
extern "C" void *g_1413fc1f0;
extern "C" void *g_1413e0398;
extern "C" void *g_1413e0380;
extern "C" Field g_1417f83f0;
extern "C" Field g_1417f84b0;
extern "C" Field g_1417f8570;
extern "C" Field g_1417f8630;
extern "C" Field *sub_140733fd0(void *, const char *, void *, int, const char *, int, int, int);
extern "C" void sub_1401895e0(Field *, const char *, void *, int, void *, int);
extern "C" void sub_1400fe770(void)
{
    char buf[0xc0];
    g_1417f83f0 = *sub_140733fd0(buf, g_140fc6ead, g_1413fc1f0, 0, g_140fc6ead, 0x1d, 0, -1);
    sub_1401895e0(&g_1417f84b0, g_140fc6ead, g_1413e0398, 4, 0, 1);
    sub_1401895e0(&g_1417f8570, g_140fc6ead, g_1413e0398, 8, 0, 1);
    sub_1401895e0(&g_1417f8630, 0, g_1413e0380, 0xc, 0, 0);
}
