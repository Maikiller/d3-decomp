extern "C" void sub_1404badf0(void *);
struct Ref {
    void *ptr;
    void *count;
    Ref() : ptr(0), count(0) {}
    Ref(Ref &&o) : ptr(o.ptr), count(o.count) { o.ptr = 0; o.count = 0; }
    Ref &operator=(Ref &&o) {
        Ref(static_cast<Ref &&>(o)).swap(*this);
        return *this;
    }
    void swap(Ref &o) {
        void *p = ptr; ptr = o.ptr; o.ptr = p;
        void *c = count; count = o.count; o.count = c;
    }
    ~Ref() { if (count) sub_1404badf0(count); }
};
struct Pred {};
extern "C" void sub_140a5f350(Ref *, __int64, __int64, Ref *, Pred);

extern "C" void sub_140a5fd70(Ref *first, Ref *last, Pred pred) {
    __int64 n = last - first;
    if (n >= 2) {
        Ref val(static_cast<Ref &&>(last[-1]));
        last[-1] = static_cast<Ref &&>(*first);
        sub_140a5f350(first, 0, n - 1, &val, pred);
    }
}
