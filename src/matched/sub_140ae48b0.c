struct Key { void *data; int size; };
void sub_140ae2a20(void *, struct Key *, char **);
void sub_140ae48b0(char *p, char *q) {
    struct Key key = { *(void **)(q + 0x40), *(int *)(q + 0x28) };
    sub_140ae2a20(p + 0x60, &key, &q);
}
