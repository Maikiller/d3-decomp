typedef void (*Callback)(char *, char *);
extern void sub_140d722e0(void *, char *);
void sub_140d71ab0(char *p) {
    char *ctx = *(char **)(p + 0x10);
    void *arg = *(void **)(*(char **)p + 0x98);
    Callback cb = *(Callback *)(ctx + 0x10);
    if (cb) cb(p, ctx);
    sub_140d722e0(arg, p);
}
