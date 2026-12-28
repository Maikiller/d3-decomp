extern char sub_140fc7078, sub_140fc7090, sub_140fc70a8;
extern void sub_140c74398(const void *, void *);

struct Base {
    void *table;
    __int64 a, b;
    Base(const Base &src) {
        table = &sub_140fc7078;
        a = b = 0;
        sub_140c74398(&src.a, &a);
    }
    ~Base();
};
struct Derived : Base {
    Derived(const Derived &src) : Base(src) { table = &sub_140fc7090; }
};

struct Owner : Derived {
    Owner(const Owner &src);
};

Owner::Owner(const Owner &src) : Derived(src)
{
    table = &sub_140fc70a8;
}
