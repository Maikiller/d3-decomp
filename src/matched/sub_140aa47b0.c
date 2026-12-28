extern void *g_14180aec8, *g_14180a340;
void sub_140175be0(void *);
void sub_140175470(void *, unsigned __int64);
typedef void (*Destroy)(void *, int);
void sub_140aa47b0(char *p) {
    void **str0 = *(void ***)(p + 0x40);
    if (str0 != g_14180aec8 && str0) {
        if (*(__int64 *)((char *)str0 + 0x10) >= 0)
            sub_140175be0(*str0);
        sub_140175470(str0, 0x28);
    }
    void **str1 = *(void ***)(p + 0x48);
    if (str1 != g_14180aec8 && str1) {
        if (*(__int64 *)((char *)str1 + 0x10) >= 0)
            sub_140175be0(*str1);
        sub_140175470(str1, 0x28);
    }
    void **str2 = *(void ***)(p + 0x50);
    if (str2 != g_14180aec8 && str2) {
        if (*(__int64 *)((char *)str2 + 0x10) >= 0)
            sub_140175be0(*str2);
        sub_140175470(str2, 0x28);
    }
    if (p != g_14180a340) {
        Destroy **obj = *(Destroy ***)(p + 0x38);
        if (obj)
            (*obj)[0](obj, 1);
        obj = *(Destroy ***)(p + 0x58);
        if (obj)
            (*obj)[0](obj, 1);
    }
}
