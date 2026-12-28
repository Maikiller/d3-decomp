extern "C" int sub_140207eb0(char *, void *, int);
extern "C" void sub_140201f50(char *, void *);
struct Object { virtual void v0(); virtual void v1(); virtual void set(char *); };
extern "C" void sub_1402070d0(char *p, void *q, void *arg) {
    if (sub_140207eb0(p, q, 0x12)) {
        ((Object *)(p + 0xe78))->set(p + 0x30);
        *(int *)(p + 0x4ac) = -1;
    }
    *(int *)(p + 0x4d0) |= 0x200;
    sub_140201f50(p + 0xe78, arg);
}
