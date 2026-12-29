struct Item { __int64 fields[7]; };
Item *sub_140298aa0(Item *, Item *, Item *, void *);

Item *sub_140298b20(Item *first, Item *last, void *cmp) {
    Item *middle = first + (last - first) / 2;
    --last;
    const __int64 step = ((last - first) + 1) / 8;
    Item *a = sub_140298aa0(first, first + step, first + step * 2, cmp);
    Item *b = sub_140298aa0(middle - step, middle, middle + step, cmp);
    Item *c = sub_140298aa0(last - step * 2, last - step, last, cmp);
    return sub_140298aa0(a, b, c, cmp);
}
