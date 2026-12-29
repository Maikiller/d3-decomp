void sub_140175490(void *, unsigned __int64);
void sub_1407d7c40(char *p) {
    *(int *)p = 0;
    *(int *)(p + 4) = -1;
    sub_140175490(p + 8, 0x10);
    *(int *)(p + 0x18) = 0;
}
