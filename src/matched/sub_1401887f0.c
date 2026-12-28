struct M { M(); ~M(); char d[8]; };
struct C { void *x; M m; C(void *a, float b); };
void sub_1401891f0(C *, void *, float);
C::C(void *a, float b) { sub_1401891f0(this, a, b); }
