extern void sub_1404badf0(void *);
void sub_140a5e9b0(char *p, char *end) {
    for (; p != end; p += 0x10)
        if (*(char **)(p + 8)) sub_1404badf0(*(char **)(p + 8));
}
