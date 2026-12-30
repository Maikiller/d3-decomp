extern "C" void sub_1405db520(void *, int);
extern "C" void sub_14020be40(void *);
struct Temp { void *data[4]; ~Temp() { sub_14020be40(this); } };
extern "C" Temp sub_14049e7c0();
extern "C" void sub_140520680(int, const Temp &, int);
void sub_1405dc4b0(void *p, int n) {
    sub_1405db520(p, n);
    if (n) sub_140520680(n, sub_14049e7c0(), 0);
}
