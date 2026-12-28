struct Base {
    Base();
    ~Base();
};
extern "C" void sub_1401eaff0(Base *);
extern "C" void sub_1403bf3b0(Base *);
extern "C" char g_14104dee8;
inline Base::Base() { sub_1401eaff0(this); }
struct sub_1403bdd80 : Base { sub_1403bdd80(); };
sub_1403bdd80::sub_1403bdd80()
{
    *(void **)this = &g_14104dee8;
    *(int *)((char *)this + 0xa18) = 0;
    sub_1403bf3b0(this);
}
