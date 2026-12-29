extern "C" void sub_140180ca0(void *, void *);
struct Meta {
    unsigned __int64 ptr;
    void *arg;
    bool owned() const { return (*(const unsigned char *)&ptr & 1) != 0; }
    ~Meta() { if (!owned()) sub_140180ca0((void *)(ptr & ~1ULL), arg); }
};
struct Base { char d[0x28]; };
struct Obj : Base, Meta {};
extern "C" void sub_140b78220(Obj *p) {
    p->~Obj();
}
