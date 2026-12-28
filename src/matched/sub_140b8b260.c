struct Pool {
    unsigned *indices;
    char *data;
    unsigned *freeList;
    unsigned reserved[3], count, capacity;
};
extern void sub_140b8bbf0(struct Pool *,unsigned);
char *sub_140b8b260(struct Pool *p,unsigned i) {
    unsigned index = p->count;
    if (index == p->capacity) sub_140b8bbf0(p,p->capacity * 2);
    p->freeList[index] = p->indices[i];
    p->indices[i] = index;
    ++p->count;
    return p->data + (unsigned __int64)index * 0x60;
}
