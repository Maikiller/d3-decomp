struct Pair { __int64 x, y; };
extern Pair empty;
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
    virtual Pair invoke();
};
struct Owner { void *vtable; Item *target; __int64 state; bool active; __int64 data[11]; __int64 total; };
Pair f(Owner *a) {
    if (a->active) return a->target->invoke();
    return Pair{};
}
