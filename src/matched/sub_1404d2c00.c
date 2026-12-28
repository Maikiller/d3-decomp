extern char *g_1416f5250;
extern void *sub_1401d1510(void *a, int id);
extern void sub_1404d46a0(void *a);
extern void sub_1404d2700(void *a, int id);
void sub_1404d2c00(int id)
{
    char *g = g_1416f5250;
    void *p = sub_1401d1510(*(void **)(g + 0xa08), id);
    if (p) {
        sub_1404d46a0(p);
        sub_1404d2700(*(void **)(g + 0xa08), id);
    }
}
