typedef struct { void *data; __int64 count, capacity; void *a, *b; } Item;
extern void sub_140175be0(void *);
void sub_140178e20(Item *p, Item *end)
{
    while (p != end) {
        if (p->capacity >= 0) sub_140175be0(p->data);
        ++p;
    }
}
