struct Item { virtual void reset(); virtual void release(); };
extern "C" void sub_140b79180(void *, Item *);
extern "C" bool sub_140b77d70(char *);
struct sub_140b781e0 { Item *item; void *owner; ~sub_140b781e0(); };
sub_140b781e0::~sub_140b781e0()
{
    sub_140b79180(owner, item);
    Item *p = item;
    if (p && sub_140b77d70((char *)p + 0x8))
        p->release();
}
