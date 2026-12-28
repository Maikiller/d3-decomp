// EH unwind funclet: conditional destructor, flag [rbp+0x38] bit 0x2, object via lea [rbp+0x50]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$1 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void z5(int,int,int,int,int);
struct R2{long long a[2]; R2(); R2(int); R2(const char*); R2(const R2&); ~R2(); int x() const; R2 op() const; const R2& ref() const; R2 operator+(const R2&) const; R2& operator+=(const R2&);}; R2 mkR2(); R2 mk2R2(int); void useR2(R2); void uR2(const R2&);
R2 sub_140f9e390(const R2* p, const R2& z, R2& z9, int a0, int a1){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); z5(1,1,1,1,1); R2 res; res = cond() ? mkR2() : mk2R2(1); return res; }
