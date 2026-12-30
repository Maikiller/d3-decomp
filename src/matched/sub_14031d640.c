extern char *g_14166efe8;
extern void sub_14031d440(void);
typedef void (*Callback)(void *, int, int);
void sub_14031d640(void) {
    char *p = g_14166efe8;
    if (p) {
        char *q = *(char **)p;
        if (q && *(Callback *)q) (*(Callback *)q)(q+0x18, *(int *)(p+0xc), 0);
        sub_14031d440();
    }
}
