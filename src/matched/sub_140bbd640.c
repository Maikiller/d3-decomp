void sub_140b8d710(void *, unsigned );
void sub_140b80580(void *);
void sub_140bbd640(char *p) {
    if (*(int *)(p + 0x10) == *(int *)(p + 0x14)) sub_140b8d710(p, *(int *)(p + 0x10) + 1);
    sub_140b80580(*(char **)(p + 0x8) + (unsigned long long)(unsigned)*(int *)(p + 0x10) * 0x80);
    ++*(int *)(p + 0x10);
}
