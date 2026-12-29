struct Base {
    Base();
    virtual ~Base();
    void *data;
};
struct Derived : Base {
    int index;
    float scale;
    Derived();
    ~Derived() override;
};
Derived::Derived() : index(0), scale(1.0f) {}
