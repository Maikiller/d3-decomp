typedef __int64 i64;
extern "C" void sub_140175be0(void *p) throw();
struct __declspec(code_seg(".text$zz")) Obj {
    void *ptr;
    i64 n;
    i64 cap;
    i64 pad;
    Obj();
    virtual ~Obj() { if (cap >= 0) { sub_140175be0(ptr); *(void *volatile *)&ptr = 0; } }
    void add(void *x);
    void fin(int mode, int z);
};
void sub_1405c2cd0(char *self)
{
    Obj o;
    o.add(self + 0x828);
    o.add(self + 0x418);
    o.add(self + 0x620);
    if (*(int *)(self + 0xa30) == 1) o.fin(2, 0);
    else if (*(int *)(self + 0xa30 + 4) == 1) o.fin(1, 0);
    else o.fin(0, 0);
}
