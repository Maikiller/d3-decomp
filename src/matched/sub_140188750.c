struct M { M(); ~M(); char d[8]; };
struct C { void *x; M m; C(void *a, int b); };
void sub_140189190(C *, void *, int);
C::C(void *a, int b) { sub_140189190(this, a, b); }
