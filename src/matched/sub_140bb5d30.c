#include <string.h>
typedef struct {int fields[5];} Item;
void sub_140bbb1f0(char *, unsigned);
Item *sub_140bb5d30(char *p) {
    if (*(unsigned *)(p + 0x10) == *(unsigned *)(p + 0x14)) sub_140bbb1f0(p, *(unsigned *)(p + 0x10) + 1);
    Item *item = (Item *)*(void **)(p + 0x8) + *(unsigned *)(p + 0x10);
    memset(item, 0, sizeof(Item));
    ++*(unsigned *)(p + 0x10);
    return item;
}
