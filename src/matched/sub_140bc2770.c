bool sub_140b86640(void *);
bool sub_140bc2770(char *p, char *out) {
    *out = 0;
    bool r = sub_140b86640(*(void **)(p + 0x88));
    if (!r) (*(char **)(p + 0x88))[0x10] = 1;
    p[0x40] = 6;
    return r;
}
