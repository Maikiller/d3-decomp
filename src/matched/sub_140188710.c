struct M { M(); ~M(); char d[8]; };
struct S { void *vt; M m; void init(void *); S(void *); };
S::S(void * x) { init(x); }
