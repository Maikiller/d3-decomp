extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_1413e03a8;
extern void *g_1413e03b8;
extern void *g_1413e0380;
extern char g_1414911d0[];
extern char g_140fc6ead[];
extern char g_141491290[];
extern char g_141491350[];
void sub_140045b40(void)
{
    sub_1401895e0(g_1414911d0, g_140fc6ead, g_1413e03a8, 0, 0, 1);
    sub_1401895e0(g_141491290, g_140fc6ead, g_1413e03b8, 8, 0, 1);
    sub_1401895e0(g_141491350, 0, g_1413e0380, 0x10, 0, 0);
}
}
