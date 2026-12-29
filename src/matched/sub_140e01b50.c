extern "C" void sub_14095a2d0(void *);
extern "C" void sub_140ee4dd0(void *);
struct X { char d[0x50]; ~X() { sub_140ee4dd0(this); } };
struct Y { char d[8]; ~Y() { sub_14095a2d0(this); } };
struct Fn {
    void (**ops)(void *, int, int); char stor[0x10];
    ~Fn() { (*ops)(stor, 0, 0); }
};
struct Inner { char pad[8]; Fn f; X x; Y y; };
struct Outer { char pad[8]; Inner in; ~Outer(); };
Outer::~Outer() {}
