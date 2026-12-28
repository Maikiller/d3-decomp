struct Item {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void invoke();
};
struct Owner { void *vtable; Item *target; __int64 state; bool active; __int64 data[11]; __int64 total; };
void f(Owner *a) {
    if (a->active) return a->target->invoke();
}
