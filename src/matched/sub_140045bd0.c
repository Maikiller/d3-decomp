extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_1413e03a8;
extern void *g_1413e0398;
extern void *g_1413e0380;
extern char g_141490f90[];
extern char g_140fc6ead[];
extern char g_141491050[];
extern char g_141491110[];
void sub_140045bd0(void)
{
    sub_1401895e0(g_141490f90, g_140fc6ead, g_1413e03a8, 0, 0, 1);
    sub_1401895e0(g_141491050, g_140fc6ead, g_1413e0398, 8, 0, 1);
    sub_1401895e0(g_141491110, 0, g_1413e0380, 0x10, 0, 0);
}
}
