void sub_1403a5300(int *);
void sub_1403a4ed0(char *p) {
    int *it = (int *)(p + 0x2e38);
    for (int i = 0; i < 0xa; ++i) sub_1403a5300(it++);
}
