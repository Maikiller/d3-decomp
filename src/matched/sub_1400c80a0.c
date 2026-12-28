extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_1413e03b8;
extern void *g_1413e03a0;
extern void *g_1413e0380;
extern char g_14179cdc0[];
extern char g_140fc6ead[];
extern char g_14179ce80[];
extern char g_14179cf40[];
extern char g_14179d000[];
extern char g_14179d0c0[];
extern char g_14179d180[];
extern char g_14179d240[];
extern char g_14179d300[];
void sub_1400c80a0(void)
{
    sub_1401895e0(g_14179cdc0, g_140fc6ead, g_1413e03b8, 0, 0, 1);
    sub_1401895e0(g_14179ce80, g_140fc6ead, g_1413e03b8, 4, 0, 1);
    sub_1401895e0(g_14179cf40, g_140fc6ead, g_1413e03b8, 8, 0, 1);
    sub_1401895e0(g_14179d000, g_140fc6ead, g_1413e03b8, 0xc, 0, 1);
    sub_1401895e0(g_14179d0c0, g_140fc6ead, g_1413e03b8, 0x10, 0, 1);
    sub_1401895e0(g_14179d180, g_140fc6ead, g_1413e03b8, 0x14, 0, 1);
    sub_1401895e0(g_14179d240, g_140fc6ead, g_1413e03a0, 0x18, 0, 1);
    sub_1401895e0(g_14179d300, 0, g_1413e0380, 0x1c, 0, 0);
}
}
