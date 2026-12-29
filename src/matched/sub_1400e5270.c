struct Field { char d[0xc0]; };
extern void sub_1401895e0(void *, const char *, void *, int, const char *, int);
extern struct Field *sub_140733fd0(void *, const char *, void *, int, const char *, int, int, int);
extern void *g_141405370, *g_1413e0398, *g_1413fc1f0, *g_1413e0380;
extern const char g_140fc6ead[];
extern char g_1417de7e0[], g_1417de8a0[], g_1417dea20[];
void sub_1400e5270(void)
{
    char buf[0xc0];
    sub_1401895e0(g_1417de7e0,g_140fc6ead,g_141405370,0,0,1);
    sub_1401895e0(g_1417de8a0,g_140fc6ead,g_1413e0398,8,0,1);
    *(struct Field *)(g_1417de7e0+0x180) = *sub_140733fd0(buf,g_140fc6ead,g_1413fc1f0,0xc,g_140fc6ead,0x40,0,-1);
    sub_1401895e0(g_1417dea20,0,g_1413e0380,0x10,0,0);
}
