void sub_140c7437a(char *, int, __int64);
char *sub_140c1cb30(char *end, int value, __int64 size) {
    char *start = end - size;
    sub_140c7437a(start, value, size);
    return start;
}
