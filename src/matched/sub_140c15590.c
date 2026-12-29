struct Args { void *a, *b; int n; };
extern void sub_140c15550(void);
extern int sub_140c233b0(void *, void (*)(void), struct Args *, __int64);
int sub_140c15590(void *a, void *b, int n) {
    struct Args args = {a, b, n};
    return sub_140c233b0(a, sub_140c15550, &args, 0x7fffffffffffffff);
}
