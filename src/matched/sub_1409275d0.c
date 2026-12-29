typedef unsigned (*Check)(void *, void *);
typedef unsigned char (*Run)(void *, void *);
unsigned char sub_1409275d0(char *p) {
    char *obj = *(char **)(p + 8);
    if ((*(Check *)(*(char **)(obj) + 0x28))(obj, *(char **)(p + 0x18)) > 1)
        return 0;
    obj = *(char **)(p + 8);
    return (*(Run *)(*(char **)(obj) + 0x70))(obj, *(char **)(p + 0x18));
}
