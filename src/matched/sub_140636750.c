inline void *operator new(unsigned __int64,void *p) { return p; }
extern "C" void sub_1401ff020(void *,void *), sub_14017db00(void *), sub_140641110(void *,void *);
struct Base {
    char data[0x2d0];
    Base(void *v) { sub_1401ff020(this,v); }
    ~Base();
};
struct Part {
    Part() { sub_14017db00(this); }
    ~Part();
};
struct Object : Base {
    Part member;
    Object(void *v) : Base(v) { sub_140641110(this,v); }
};
extern "C" void *sub_140636750(void *p,void *v) { return new(p) Object(v); }
