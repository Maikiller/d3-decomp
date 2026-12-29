struct Field { char d[0xc0]; };
extern "C" void sub_1401895e0(void *, const char *, void *, int, const char *, int);
extern "C" Field *sub_140733fd0(void *, const char *, void *, int, const char *, int, int, int);
extern "C" void *g_141405370, *g_1413fc1f0, *g_1413e0380;
extern "C" const char g_140fc6ead[];
extern "C" char g_141805fd0[], g_141806150[];
void sub_140107070()
{
    sub_1401895e0(g_141805fd0, g_140fc6ead, g_141405370, 0, 0, 0x1);
    char buf[0xc0];
    *(Field *)(g_141805fd0 + 0xc0) = *sub_140733fd0(buf, g_140fc6ead, g_1413fc1f0, 0x8, g_140fc6ead, 0x3e, 0, -1);
    sub_1401895e0(g_141806150, 0, g_1413e0380, 0xc, 0, 0);
}
