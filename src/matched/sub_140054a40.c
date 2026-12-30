struct Field { char data[0xc0]; };
extern "C" const char g_140fc6ead[];
extern "C" void *g_1413fc1f0;
extern "C" void *g_1413fc208;
extern "C" void *g_1413e0380;
extern "C" Field g_1416de520;
extern "C" Field g_1416de5e0;
extern "C" Field g_1416de6a0;
extern "C" Field g_1416de760;
extern "C" Field g_1416de820;
extern "C" Field *sub_140733fd0(void *, const char *, void *, int, const char *, int, int, int);
extern "C" void sub_1401895e0(Field *, const char *, void *, int, void *, int);
extern "C" void sub_140054a40(void)
{
    char buf[0xc0];
    g_1416de520 = *sub_140733fd0(buf, g_140fc6ead, g_1413fc1f0, 0, g_140fc6ead, 0x28, 0, -1);
    sub_1401895e0(&g_1416de5e0, g_140fc6ead, g_1413fc208, 0x4, 0, 1);
    sub_1401895e0(&g_1416de6a0, g_140fc6ead, g_1413fc208, 0x8, 0, 1);
    sub_1401895e0(&g_1416de760, g_140fc6ead, g_1413fc208, 0xc, 0, 1);
    sub_1401895e0(&g_1416de820, 0, g_1413e0380, 0x10, 0, 0);
}
