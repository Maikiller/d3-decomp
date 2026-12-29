extern char *sub_140ebb4c0(char **, void *, int, char *);
void sub_140eb7f80(char **p, void *src) {
    char *node = sub_140ebb4c0(p, src, 0, *p);
    if (*p) *(char **)(*p + 0x8) = node;
    else p[1] = node;
    *p = node;
}
