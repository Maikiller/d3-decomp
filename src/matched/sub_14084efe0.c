extern "C" {
extern void *g_14180aec8, *g_1417a8920;
void sub_140175be0(void *);
void sub_140175470(void *, unsigned __int64);
void sub_14084efe0(char *self)
{
    void **p = *(void ***)(self + 0x48);
    if (p != g_14180aec8 && p) {
        if (*(__int64 *)((char *)p + 0x10) >= 0)
            sub_140175be0(*p);
        sub_140175470(p, 0x28);
    }
    if (self != g_1417a8920) {
        void *o = *(void **)(self + 0x40);
        if (o)
            (**(void (***)(void *, int))o)(o, 1);
    }
}
}
