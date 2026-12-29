typedef struct { char data[0xe0]; } Item;
extern Item *sub_140298aa0(Item *, Item *, Item *, void *);
Item *sub_14044cbb0(Item *first, Item *last, void *cmp) {
    Item *mid = first + (last - first) / 2;
    --last;
    __int64 step = (last - first + 1) / 8;
    Item *a = sub_140298aa0(first, first + step, first + 2 * step, cmp);
    Item *b = sub_140298aa0(mid - step, mid, mid + step, cmp);
    Item *c = sub_140298aa0(last - 2 * step, last - step, last, cmp);
    return sub_140298aa0(a, b, c, cmp);
}
