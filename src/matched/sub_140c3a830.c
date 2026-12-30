extern void sub_140c49850(void *, void *, void *, void *);
void sub_140c3a830(char *p, char *node) {
    sub_140c49850(p+0x10, *(void **)(p+0x18), node, node);
    *(char **)(node+0x628) = p;
    ++*(__int64 *)(p+8);
}
