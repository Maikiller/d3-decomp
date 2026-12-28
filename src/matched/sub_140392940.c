typedef int (*F)(void *);
extern void f(char *);
void sub_140392940(char *p, int v) {
    __int64 i = (*(F **)p)[0x330 / 8](p);
    p += i * 0x30a0;
    f(p + 0x2e0);
    *(int *)(p + 0x7ac) = v;
}
