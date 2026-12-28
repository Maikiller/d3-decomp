struct M { M(); ~M(); char d[8]; };
struct S { void *vt; M m; void init(float); S(float); };
S::S(float x) { init(x); }
