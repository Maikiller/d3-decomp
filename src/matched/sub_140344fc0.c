struct Entry { int values[3]; };
extern struct Entry *sub_1403448b0(struct Entry *, struct Entry *, void *);
int sub_140344fc0(char *p, void *key) {
    struct Entry *begin = *(void * *)(p + 0x58);
    struct Entry *end = begin + *(__int64 *)(p + 0x60);
    return sub_1403448b0(begin, end, key) != end;
}
