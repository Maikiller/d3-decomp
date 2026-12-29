void sub_140b86830(void *, unsigned );
void *sub_140bfeee0(char *p) {
    if (*(int *)(p + 0x10) == *(int *)(p + 0x14)) sub_140b86830(p, *(int *)(p + 0x10) + 1);
    return *(char **)(p + 0x8) + (unsigned long long)(unsigned)(*(int *)(p + 0x10))++ * 0x10;
}
