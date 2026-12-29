extern void *g_14180aec8, *g_141808f38;
extern void sub_140175be0(void *);
extern void sub_140175470(void *, unsigned __int64);

void sub_14098f900(char *self) {
    void **p = *(void ***)(self + 0x20);
    if (p != g_14180aec8 && p) {
        if (*(__int64 *)((char *)p + 0x10) >= 0)
            sub_140175be0(*p);
        sub_140175470(p, 0x28);
    }
    p = *(void ***)(self + 0x28);
    if (p != g_14180aec8 && p) {
        if (*(__int64 *)((char *)p + 0x10) >= 0)
            sub_140175be0(*p);
        sub_140175470(p, 0x28);
    }
    p = *(void ***)(self + 0x30);
    if (p != g_14180aec8 && p) {
        if (*(__int64 *)((char *)p + 0x10) >= 0)
            sub_140175be0(*p);
        sub_140175470(p, 0x28);
    }
    if (self != g_141808f38) {
        void *obj = *(void **)(self + 0x18);
        if (obj)
            (**(void (***)(void *, int))obj)(obj, 1);
    }
}
