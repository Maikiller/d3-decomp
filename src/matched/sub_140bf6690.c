struct Item { virtual void reset(int) = 0; };
struct Owner {
    virtual void first() = 0;
    virtual void second() = 0;
    virtual void third() = 0;
    virtual void fourth() = 0;
    virtual void fifth() = 0;
    virtual void sixth() = 0;
    virtual void seventh() = 0;
    virtual void release(Item *) = 0;
};
extern "C" void sub_140bf6690(Owner *o, Item *p)
{
    if (p) {
        p->reset(0);
        o->release(p);
    }
}
