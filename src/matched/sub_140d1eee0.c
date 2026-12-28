extern void sub_140d1fb50(void *);

int sub_140d1eee0(char *p) {
    sub_140d1fb50(*(void **)(p + 0x200));
    *(__int64 *)(p + 0x200) = -1;
    return 0;
}
