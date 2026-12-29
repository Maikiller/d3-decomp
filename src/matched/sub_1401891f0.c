void sub_14017dbf0(void *);

void sub_1401891f0(char *p, int mode, float v) {
    sub_14017dbf0(p + 8);
    *(float *)p = v;
    *(int *)(p + 0x20) = 5;
}
