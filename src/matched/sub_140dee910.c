struct Tmp;
extern "C" void sub_14092f390(Tmp *);
extern "C" void sub_14092f430(Tmp *);
extern "C" void sub_1408fd500(void *, Tmp *);
extern "C" bool sub_140dee7d0(void *, Tmp *);
struct Tmp {
    char d[0x28];
    Tmp() { sub_14092f390(this); }
    ~Tmp() { sub_14092f430(this); }
};
bool sub_140dee910(void *a, void *b)
{
    Tmp t;
    sub_1408fd500(b, &t);
    return sub_140dee7d0(a, &t);
}
