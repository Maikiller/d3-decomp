extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_1413e0370;
extern void *g_1413e03b8;
extern void *g_1413e0398;
extern void *g_1413e0380;
extern char g_141477be0[];
extern char g_140fc6ead[];
extern char g_141477ca0[];
extern char g_141477d60[];
extern char g_141477e20[];
extern char g_141477ee0[];
extern char g_141477fa0[];
void sub_140030780(void)
{
    sub_1401895e0(g_141477be0, g_140fc6ead, g_1413e0370, 0, 0, 0x800);
    sub_1401895e0(g_141477ca0, g_140fc6ead, g_1413e03b8, 0xc, 0, 1);
    sub_1401895e0(g_141477d60, g_140fc6ead, g_1413e0398, 0x10, 0, 1);
    sub_1401895e0(g_141477e20, g_140fc6ead, g_1413e0398, 0x14, 0, 1);
    sub_1401895e0(g_141477ee0, g_140fc6ead, g_1413e0398, 0x18, 0, 1);
    sub_1401895e0(g_141477fa0, 0, g_1413e0380, 0x1c, 0, 0);
}
}
