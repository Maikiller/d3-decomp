extern void sub_140d70c60(void *, char *);
void sub_140daf4b0(char *p) {
    char *s = p + 0x418;
    if (s[0x20]) {
        if (*(void **)s) sub_140d70c60(*(void **)(p + 0xa0), s);
        *(__int64 *)(s + 0x8) = 0;
        *(__int64 *)(s + 0x10) = 0;
        *(int *)(s + 0x18) = 0;
    }
}
