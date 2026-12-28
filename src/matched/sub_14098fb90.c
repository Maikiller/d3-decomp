extern "C" {
extern void *g_14180aec8, *g_141808f48;
void sub_140175be0(void *);
void sub_140175470(void *, unsigned __int64);
void sub_14098fb90(char *self)
{
    void **p = *(void ***)(self + 0x20);
    if (p != g_14180aec8 && p) {
        if (*(__int64 *)((char *)p + 0x10) >= 0)
            sub_140175be0(*p);
        sub_140175470(p, 0x28);
    }
    if (self != g_141808f48) {
        void *o = *(void **)(self + 0x18);
        if (o)
            (**(void (***)(void *, int))o)(o, 1);
    }
}
}
