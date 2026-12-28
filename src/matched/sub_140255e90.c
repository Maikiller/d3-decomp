extern "C" void sub_1401204a0(void *);
extern "C" void sub_1401204b0(void *);
extern "C" void sub_14025c990();
extern "C" int sub_140256110(void *, int, int, int, void (*)(), int, int, int, int);
struct Guard {
    void *p;
    Guard(void *q) : p(q) { sub_1401204a0(q); }
    ~Guard() { sub_1401204b0(p); }
};
extern "C" int sub_140255e90(void *p, int a, int b)
{
    Guard guard(p);
    return sub_140256110(p, 1, 0x16, a, sub_14025c990, 1, -1, 0, b);
}
