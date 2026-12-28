extern void sub_1401652e0(void *);

void sub_140165260(char **p) {
    char *end = *(char **)((char *)p + 0x8);
    for (char *it = *p; it != end; it += 0xa0)
        sub_1401652e0(it);
}
