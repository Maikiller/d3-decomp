typedef struct { char pad[0xc80]; int id; } Item;
typedef struct { void *fields[7]; Item **items; unsigned __int64 count; } Table;
extern Table *sub_14166ef38;

Item *f(int id)
{
    unsigned i;
    if (sub_14166ef38) {
        for (i = 0; i < sub_14166ef38->count; ++i) {
            Item *item = sub_14166ef38->items[i];
            if (item->id == id)
                return item;
        }
    }
    return 0;
}
