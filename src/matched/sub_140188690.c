struct M { M(); ~M(); char d[8]; };
struct S { void *vt; M m; void init(int); S(int); };
S::S(int x) { init(x); }
