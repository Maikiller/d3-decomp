extern void sub_14083e860(void *);

void sub_140e317b0(char **p) {
    char *end = *(char **)((char *)p + 0x8);
    for (char *it = *p; it != end; it += 0x70)
        sub_14083e860(it);
}
