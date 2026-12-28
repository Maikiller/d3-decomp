char *sub_140761cd0(void);
int sub_1407666f0(void) {
    int count = -1;
    for (char *p = sub_140761cd0(); p; p = *(char **)(p + 0x20))
        ++count;
    return count;
}
