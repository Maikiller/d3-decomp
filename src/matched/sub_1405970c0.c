extern void sub_1405989a0(int);
extern int sub_140c74e60(void *, void *, int, void *, void *);
extern int sub_140170f40(int, int, int);
extern char g_1410678d8[];
extern void sub_140170df0(int, int, int, const char *);
extern void sub_140592380(void);

int sub_1405970c0(void *a, void *b, int n, void *c, void *d)
{
    sub_1405989a0(0);
    int result = sub_140c74e60(a, b, n, c, d);
    if (result == 0x26) {
        if (sub_140170f40(2, 3, 0)) sub_140170df0(2, 3, 0, g_1410678d8);
        sub_1405989a0(1);
        result = sub_140c74e60(a, b, n, c, d);
        if (result == 0x26) sub_140592380();
    }
    return result;
}
