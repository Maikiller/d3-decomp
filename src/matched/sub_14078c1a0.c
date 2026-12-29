extern int sub_140b01e10(char **);
int sub_14078c1a0(char *p) {
    char **field = (char **)(p + 0x8);
    int result = 0;
    if (*field && *(char **)(*field + 0x8)) result = sub_140b01e10(field);
    *(int *)(p + 0x14) = result;
    return result;
}
