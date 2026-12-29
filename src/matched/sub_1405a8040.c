typedef struct { int key; } Item;
extern Item *sub_1405a7fc0(Item *, Item *, Item *, void *);

Item *sub_1405a8040(Item *first, Item *end, void *cmp) {
    Item *mid = first + (end - first) / 2;
    --end;
    __int64 step = (end - first + 1) / 8;
    Item *left = sub_1405a7fc0(first, first + step, first + step * 2, cmp);
    Item *center = sub_1405a7fc0(mid - step, mid, mid + step, cmp);
    Item *right = sub_1405a7fc0(end - step * 2, end - step, end, cmp);
    return sub_1405a7fc0(left, center, right, cmp);
}
