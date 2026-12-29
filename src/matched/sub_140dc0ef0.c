int sub_140dc2f30(void *);
int sub_140dc0ef0(void *p) {
    int i;
    for (i = 0;
    i < 0x7;
    ++i)
        if (!sub_140dc2f30(p)) break;
    return i;
}
