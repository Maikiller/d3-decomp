extern "C" void *sub_140175460(unsigned __int64);
extern "C" void sub_140ac12d0(void *);
struct T { char d[0x58]; T() { sub_140ac12d0(this); } };
struct RcBase { virtual void a(); int uses, weaks; RcBase() : uses(1), weaks(1) {} };
struct Rc : RcBase {
    T obj;
    virtual void a();
    Rc() {}
    void *operator new(unsigned __int64 n) { return sub_140175460(n); }
    void operator delete(void *);
};
struct SP {
    T *p; Rc *r;
    SP(T *a, Rc *b) : p(a), r(b) {}
    SP(const SP &);
    ~SP();
};
extern "C" SP sub_140aa5000()
{
    Rc *r = new Rc;
    SP s(&r->obj, r);
    return s;
}
