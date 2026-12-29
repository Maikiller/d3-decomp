struct Item { int fields[11]; };
struct Array { struct Item *items; int count; };
struct Array *sub_1407d2bf0(void);
int sub_1407d2c20(int i) {
    struct Array *a = sub_1407d2bf0();
    if (i >= 0 && i < a->count) return a->items[i].fields[3];
    return -1;
}
