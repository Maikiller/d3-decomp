void *memset(void *, int, unsigned __int64);
void sub_140175be0(char *);
void sub_140dd0ab0(char * p) {
    if (p) {
        if (*(char * *)(p + 0x8)) sub_140175be0(*(char * *)(p + 0x8));
        if (*(char * *)(p + 0x10)) sub_140175be0(*(char * *)(p + 0x10));
        memset(p, 0, 0x20);
    }
}
