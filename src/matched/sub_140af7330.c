struct Temp {
    __int64 fields[4];
    Temp(void *, void *);
    ~Temp();
};
extern "C" void sub_140b19290(Temp *, void *, void *, int);
extern "C" void sub_140b19340(Temp *);
extern "C" bool sub_140af73a0(void *, Temp *);
inline Temp::Temp(void *a, void *b) { sub_140b19290(this, a, b, -1); }
inline Temp::~Temp() { sub_140b19340(this); }
bool sub_140af7330(void *p, void *a, void *b) {
    Temp tmp(a, b);
    return sub_140af73a0(p, &tmp);
}
