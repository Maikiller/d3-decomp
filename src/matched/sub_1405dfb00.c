struct K { void *p; };
extern "C" __declspec(noalias) void *sub_1401f7cd0(void *, const K &);
extern "C" __declspec(noalias) void *sub_14010e1b0(void *, const K &);
extern "C" void sub_1401f7e40(void *, void *, void *);
struct T { void *o; void f(K x) { sub_1401f7e40(this, sub_14010e1b0((char *)this + 0xc, x), sub_1401f7cd0((char *)this + 0x8, x)); } };
void sub_1405dfb00(T *t, K x) { t->f(x); }
