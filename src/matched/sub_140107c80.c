struct Field { char data[0xc0]; };
extern "C" const char g_140fc6ead[];
extern "C" void *g_1413fc1f0;
extern "C" void *g_1413e0398;
extern "C" void *g_1413e0380;
extern "C" Field g_141807110;
extern "C" Field g_1418071d0;
extern "C" Field g_141807290;
extern "C" Field g_141807350;
extern "C" Field g_141807410;
extern "C" Field *sub_140733fd0(void *, const char *, void *, int, const char *, int, int, int);
extern "C" void sub_1401895e0(Field *, const char *, void *, int, void *, int);
extern "C" void sub_140107c80(void)
{
    char buf[0xc0];
    g_141807110 = *sub_140733fd0(buf, g_140fc6ead, g_1413fc1f0, 0, g_140fc6ead, 0x37, 0, -1);
    sub_1401895e0(&g_1418071d0, g_140fc6ead, g_1413e0398, 0x4, 0, 1);
    sub_1401895e0(&g_141807290, g_140fc6ead, g_1413e0398, 0x8, 0, 1);
    sub_1401895e0(&g_141807350, g_140fc6ead, g_1413e0398, 0xc, 0, 1);
    sub_1401895e0(&g_141807410, 0, g_1413e0380, 0x10, 0, 0);
}
