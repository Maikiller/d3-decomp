extern char g_14106e488[], g_14106e430[];
extern "C" void sub_1408f9db0(void *);
struct Base { void *table; ~Base() { table = g_14106e430; } };
struct sub_1405dc7c0 { ~sub_1405dc7c0() noexcept(false); };
struct Field : sub_1405dc7c0 { ~Field() {} };
struct Derived : Base {
    Field field;
    ~Derived() noexcept(false) {
        table = g_14106e488;
        sub_1408f9db0(this);
    }
};
void sub_1405dc8f0(Derived *p) { p->~Derived(); }
