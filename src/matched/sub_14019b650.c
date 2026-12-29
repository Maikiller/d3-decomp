extern char g_141482340[];
extern void sub_14019c3d0(void *, int *, int);
extern void sub_14036fe30(void);
extern int sub_140374280(void);
static __forceinline void prepare(void)
{
    int n = 6;
    sub_14019c3d0(g_141482340, &n, 0);
    sub_14036fe30();
}
int sub_14019b650(void)
{
    prepare();
    return sub_140374280();
}
