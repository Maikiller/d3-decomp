extern void sub_140175490(void *, int);
void sub_140733f70(char *p) {
    sub_140175490(p, 0x198);
    p[4] = -1;
    *(float *)(p + 0x168) = 1.0f;
    *(float *)(p + 0x16c) = 2.0f;
    *(int *)(p + 0x3c) = -1;
}
