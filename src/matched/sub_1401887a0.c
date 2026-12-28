struct M { M(); ~M(); char d[8]; };
struct C { void *x; M m; C(void *a, int b); };
void sub_1401891c0(C *, void *, int);
C::C(void *a, int b) { sub_1401891c0(this, a, b); }
