extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_1413f76b0;
extern void *g_1413e0398;
extern void *g_1413e0380;
extern char g_1416e0e70[];
extern char g_140fc6ead[];
extern char g_1416e0f30[];
extern char g_1416e0ff0[];
void sub_140054d90(void)
{
    sub_1401895e0(g_1416e0e70, g_140fc6ead, g_1413f76b0, 0xc, 0, 1);
    sub_1401895e0(g_1416e0f30, g_140fc6ead, g_1413e0398, 0x64, 0, 1);
    sub_1401895e0(g_1416e0ff0, 0, g_1413e0380, 0x68, 0, 0);
}
}
