extern "C" void sub_140175be0(void *);
extern "C" void sub_140175470(void *, unsigned __int64);
extern "C" void *g_14180aec8;
__forceinline void kill(void **s) {
    if (s != g_14180aec8 && s) {
        if (*(long long *)((char *)s + 0x10) >= 0) sub_140175be0(*s);
        sub_140175470(s, 0x28);
    }
}
extern "C" void sub_1409a3ac0(char *p) {
    kill(*(void ***)(p + 0x18));
    kill(*(void ***)(p + 0x20));
    kill(*(void ***)(p + 0x58));
    kill(*(void ***)(p + 0x60));
}
