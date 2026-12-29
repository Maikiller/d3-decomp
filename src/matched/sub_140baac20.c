extern unsigned sub_140baacf0(char *,unsigned *,unsigned);
char *sub_140baac20(char *p, unsigned *key) {
    unsigned h = *key;
    h ^= h >> 0x10;
    h *= 0x85ebca6b;
    h ^= h >> 0xd;
    h *= 0xc2b2ae35;
    h ^= h >> 0x10;
    unsigned i = sub_140baacf0(p, key, h & (*(unsigned *)(p + 0x20) - 1));
    if (i != 0xffffffff) return *(char **)(p + 0x8) + ((unsigned __int64)i << 0x5);
    return 0;
}
