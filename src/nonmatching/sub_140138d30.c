struct Item { char data[16]; __int64 size, capacity; };
extern void *sub_140175460(__int64);
Item * f(void) {
    Item *a = (Item *)sub_140175460(32);
    if (a) {
        a->size = 0;
        a->capacity = 15;
        a->data[0] = 0;
    }
    return a;
}
