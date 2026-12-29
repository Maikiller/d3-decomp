struct Item { virtual void reset(); virtual void release();
};
extern "C" bool sub_140b77d70(char *);
struct sub_140b780c0 {
    Item *item;
    ~sub_140b780c0();
};
sub_140b780c0::~sub_140b780c0() { Item *p = item;
    if (p && sub_140b77d70((char *)p + 0x8)) p->release();
}
