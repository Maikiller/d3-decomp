typedef struct { int a,b,c; } Item;
extern void sub_140bfa8a0(Item *, Item *, unsigned);

void sub_140bfa8d0(char *p, unsigned index) {
    Item *item = *(Item **)(p + 8) + index;
    sub_140bfa8a0(item, item + 1, *(unsigned *)(p + 0x10) - index - 1);
    --*(unsigned *)(p + 0x10);
}
