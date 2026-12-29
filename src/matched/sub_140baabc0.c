extern unsigned sub_140baacb0(char *,unsigned *,unsigned);
char *sub_140baabc0(char *p, unsigned *key) {
    unsigned h = *key;
    h ^= h >> 0x10;
    h *= 0x85ebca6b;
    h ^= h >> 0xd;
    h *= 0xc2b2ae35;
    h ^= h >> 0x10;
    unsigned i = sub_140baacb0(p, key, h & (*(unsigned *)(p + 0x20) - 1));
    if (i != 0xffffffff) return *(char **)(p + 0x8) + ((unsigned __int64)i << 0x4);
    return 0;
}
