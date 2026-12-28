extern "C" int sub_140207eb0(char *, void *, int);
extern "C" void sub_1402021f0(char *, void *);
struct Object { virtual void v0(); virtual void v1(); virtual void set(char *); };
extern "C" void sub_140207140(char *p, void *q, void *arg) {
    if (sub_140207eb0(p, q, 0x9)) {
        ((Object *)(p + 0xd58))->set(p + 0x30);
        *(int *)(p + 0x4ac) = -1;
    }
    *(int *)(p + 0x4d0) |= 0x200;
    sub_1402021f0(p + 0xd58, arg);
}
