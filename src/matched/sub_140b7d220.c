extern unsigned char sub_140b77d70(char *);
void sub_140b7d220(char **slot) {
    char *p = *slot;
    *slot = 0;
    if (p && sub_140b77d70(p + 0x8))
        (*(void (**)(char *))(*(char **)p + 0x8))(p);
}
