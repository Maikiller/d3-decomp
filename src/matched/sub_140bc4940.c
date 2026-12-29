extern char *sub_140b7bef0(char *, void *);
extern int sub_140bc51e0(void *,int,int,unsigned char);
int sub_140bc4940(char *p, void *key) {
    char *v = sub_140b7bef0(p + 0x10, key);
    if (!v) return 0;
    return sub_140bc51e0(*(void **)(v + 0x20), 0, *(int *)(v + 0x10), 1);
}
