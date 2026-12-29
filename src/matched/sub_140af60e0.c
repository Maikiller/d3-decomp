int sub_140b01cf0(void *);

int sub_140af60e0(char *p) {
    int n = sub_140b01cf0(p);
    (*(void (**)(void *, int))(*(char **)p + 0x80))(p, n);
    return n;
}
