extern void sub_140175be0(void *p);
extern void *vt_140fea7b0[];

#pragma code_seg(".helper")
struct Arr {
    void *p;
    __int64 n;
    __int64 cap;
    ~Arr() { if (cap >= 0) { sub_140175be0(p); p = 0; } }
};
#pragma code_seg()
struct A { void *vt; Arr a; ~A(); };

A::~A() { vt = vt_140fea7b0; }
