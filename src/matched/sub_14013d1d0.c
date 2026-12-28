struct Item {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual bool get();
};
bool f(Item **a) {
    Item *obj = a[8];
    return obj ? obj->get() : 0;
}
