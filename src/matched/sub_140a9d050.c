unsigned char sub_140a9cff0(char *);
void sub_140a9d050(char *p, char *v) {
    if (!sub_140a9cff0(p)) *(char **)(p + 0x208) = v;
}
