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
    virtual bool begin();
};
extern bool sub_14015fda0(void *);
extern void sub_14015d4e0(void *);
bool f(Item *a) {
    if (!a->begin()) return false;
    bool result = sub_14015fda0(a);
    if (result) sub_14015d4e0(a);
    return result;
}
