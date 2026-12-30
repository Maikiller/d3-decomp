int sub_1407d7840(void *, int, int);
int sub_14073a9c0(void *);
int sub_1403f4260(void *p, int mode) {
    if (p && sub_1407d7840(p, mode, 1)) return sub_14073a9c0(p) != 0;
    return 0;
}
