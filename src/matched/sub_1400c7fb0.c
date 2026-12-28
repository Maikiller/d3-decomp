extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_1413e0370;
extern void *g_1413e03b8;
extern void *g_1413e03a0;
extern void *g_1413e0380;
extern char g_14179d3c0[];
extern char g_140fc6ead[];
extern char g_14179d480[];
extern char g_14179d540[];
extern char g_14179d600[];
extern char g_14179d6c0[];
void sub_1400c7fb0(void)
{
    sub_1401895e0(g_14179d3c0, g_140fc6ead, g_1413e0370, 0, 0, 1);
    sub_1401895e0(g_14179d480, g_140fc6ead, g_1413e03b8, 0xc, 0, 1);
    sub_1401895e0(g_14179d540, g_140fc6ead, g_1413e03b8, 0x10, 0, 1);
    sub_1401895e0(g_14179d600, g_140fc6ead, g_1413e03a0, 0x14, 0, 1);
    sub_1401895e0(g_14179d6c0, 0, g_1413e0380, 0x18, 0, 0);
}
}
