void sub_14010ef00(void *);
struct S { void *a; void *p; void f() noexcept; };
void S::f() noexcept { if (p) sub_14010ef00(p); }
