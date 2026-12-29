int sub_140cbe540(char *, int, int);
int sub_140c800b0(char *p, int x) {
    int result = sub_140cbe540(p, x, 0);
    if (!result) {
        *(int *)(p + 0x11608) = x;
        *(int *)(p + 0x1160c) = 0;
    }
    return result;
}
