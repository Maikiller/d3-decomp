extern "C" void sub_14092f390(void *);
extern "C" void sub_14092f430(void *);
extern "C" void sub_1408fd500(void *, void *);
extern "C" void sub_140deab60(void *, void *, void *, void *);
struct O { char d[0x28]; O() { sub_14092f390(this); } ~O() { sub_14092f430(this); } };
extern "C" void sub_140de9df0(void *a, void *b, void *c, void *d)
{
    O o;
    sub_1408fd500(b, &o);
    sub_140deab60(a, &o, c, d);
}
