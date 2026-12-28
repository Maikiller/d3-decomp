struct Item {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual bool invoke(void *, int);
};
struct Owner { void *vtable; Item *target; __int64 state; bool active; __int64 data[11]; __int64 total; };
bool f(Owner *a, void *buf, int n) {
    a->total += n;
    if (a->active) return a->target->invoke(buf, n);
    return false;
}
