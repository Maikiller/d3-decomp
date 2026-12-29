int sub_140701fe0(int);

void sub_1404ef030(char *p, int mode, int *out) {
    int code;
    if (*(void **)(p + 0x1c8) && !mode)
        code = 0x17;
    else
        code = 0x16;
    *out = sub_140701fe0(code);
}
