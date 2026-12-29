struct VT { void (*manage)(void *, void *, int); };
typedef void (*P)();
extern "C" void sub_140e0aa70();
struct Fn { void *invoke; VT *table; char storage[0x10]; ~Fn() { void (*m)(void *, void *, int) = table->manage; m(storage, 0, 0); } };
struct Fn2 { void *invoke; VT *table; char storage[0x10]; ~Fn2() { table->manage(storage, 0, 0); } };
struct W { Fn2 f; ~W() {} };
struct B { void *x; W w; char pad[0x10]; };
B sub_140dffae0(P &&, char *&&, void *, void *); Fn sub_140dfe880(B &&); void sub_140e2b710(void *, Fn &);
#define H extern "C" void sub_140e041e0(void *self, void *a, void *c) {
#define G sub_140dffae0(&sub_140e0aa70, (char *)self + 0, a, c)
__forceinline void go(void *self, B &&b) { Fn r = sub_140dfe880((B &&)b); sub_140e2b710(self, r); }
H go(self, G); }
