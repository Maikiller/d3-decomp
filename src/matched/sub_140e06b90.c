struct Item { virtual void first() = 0; virtual bool ready() = 0; };
extern char *sub_140dfe970(Item *);
unsigned char sub_140e06b90(char *p) {
    Item **item = (Item **)(p + 0x8);
    if (!(*item)->ready()) return sub_140dfe970(*item)[0xa8];
    return 1;
}
