extern int sub_1405244c0(void *);

void sub_140524bf0(void *p) {
    if (!sub_1405244c0(p)) {
        *(int *)((char *)p + 0x50) |= 0x8;
        *(int *)((char *)p + 0x15c) = 0x1;
        *(int *)((char *)p + 0x90) = 0x2;
    }
}
