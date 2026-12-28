int sub_140178fb0(void *, int *, int);
int sub_140ad1010(void *p, int n) {
    int count = 1;
    return sub_140178fb0(p, &count, n) - 1;
}
