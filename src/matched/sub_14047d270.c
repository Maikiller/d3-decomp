extern "C" { void sub_1401ff020(void *); void sub_1401ff980(void *); void sub_14017db00(void *); void sub_14017db80(void *); void sub_1407f7f90(void *); void sub_1407f8670(void *); }
struct Head { __int64 data[0x2d0 / 8]; __forceinline Head() { sub_1401ff020(this); } __forceinline ~Head() { sub_1401ff980(this); } };
struct Name { char data[0x18]; __forceinline Name() { sub_14017db00(this); } __forceinline ~Name() { sub_14017db80(this); } };
struct List { char data[0x30]; __forceinline List() { sub_1407f7f90(this); } __forceinline ~List() { sub_1407f8670(this); } };
struct Wrap { Head value; __forceinline Wrap() {} __forceinline ~Wrap() {} };
struct Ctx {
    int id;
    Head head;
    Name name;
    int a, b;
    List list;
    __int64 c, d;
    Wrap tail;
    int e;
    __forceinline Ctx() : id(-1), a(0), b(-1), c(0), d(0), e(0) {}
    void sub_14047a490(char *);
    void sub_14047bff0(int);
    void sub_14047f560();
    void sub_1404815d0();
};
struct Vec { char *data; unsigned __int64 count; };
extern "C" void sub_14047d270(int kind, Vec *items)
{
    Ctx ctx;
    for (unsigned i = 0; i < items->count; ++i) {
        ctx.sub_14047a490(items->data + i * 0x320ull);
        if (kind == 0)
            ctx.sub_14047bff0(1);
        else if (kind == 1)
            ctx.sub_14047f560();
        else
            ctx.sub_1404815d0();
    }
}
