extern unsigned sub_140c1e850(void *,int,int);
extern unsigned sub_140b882e0(char *,void *,unsigned);
char *sub_140b88180(char *p, void *key) {
    unsigned h = sub_140c1e850(key, 0x9, 0);
    unsigned i = sub_140b882e0(p, key, h & (*(unsigned *)(p + 0x20) - 1));
    if (i != 0xffffffff) return *(char **)(p + 0x8) + (unsigned __int64)i * 0x58;
    return 0;
}
