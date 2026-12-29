struct Message {
    virtual void reserved0() = 0;
    virtual void reserved1() = 0;
    virtual void reserved2() = 0;
    virtual void reserved3() = 0;
    virtual bool valid() const = 0;
};
struct Outer;
extern "C" Outer *g_141871e08;
struct Outer {
    void *table;
    void *unknown;
    unsigned bits[1];
    int size;
    void *pad;
    Message *first;
    void *pad2[2];
    Message *second;
    Message *third;
    bool has_first() const { return (bits[0] & 2u) != 0; }
    bool has_second() const { return (bits[0] & 16u) != 0; }
    bool has_third() const { return (bits[0] & 32u) != 0; }
    const Message &get_first() const { return first != 0 ? *first : *g_141871e08->first; }
    const Message &get_second() const { return second != 0 ? *second : *g_141871e08->second; }
    const Message &get_third() const { return third != 0 ? *third : *g_141871e08->third; }
};
extern "C" bool sub_140ee7200(Outer *p)
{
    if ((p->bits[0] & 2u) != 2u) return false;
    if (p->has_first()) {
        if (!p->get_first().valid()) return false;
    }
    if (p->has_second()) {
        if (!p->get_second().valid()) return false;
    }
    if (p->has_third()) {
        if (!p->get_third().valid()) return false;
    }
    return true;
}
