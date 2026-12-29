extern void sub_140175be0(void *), sub_140175470(void *, int);
void sub_140ad26e0(char *p) {
    if (p) {
        if (*(__int64 *)(p + 0x10) >= 0) sub_140175be0(*(void **)p);
        sub_140175470(p, 0x28);
    }
}
