void *memset(void *, int, unsigned __int64);
typedef struct { int fields[7]; } Item;
typedef struct { __int64 tag; Item *items; unsigned count, capacity; } List;
void sub_140ba2ec0(List *, unsigned);
Item *sub_140b9ff40(List *p) {
    if (p->count == p->capacity) sub_140ba2ec0(p, p->count + 1);
    Item *item = &p->items[p->count];
    memset(item, 0, sizeof(*item));
    ++p->count;
    return item;
}
