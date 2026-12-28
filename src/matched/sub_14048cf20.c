extern int sub_1408603c0(int);
int *sub_14048cf20(int *p, int *end) {
    while (p != end && sub_1408603c0(*p) != 0x1) ++p;
    return p;
}
