struct R { R(const R &); ~R(); char d[0x20]; };
typedef R (*F)(int);
struct T { char p[0x70]; F f; };
struct S { char p[0x20]; T *t; };
void sub_14017dba0(void *, const R &);
void sub_1406fb1d0(void *a, S *s, int *c, void *d) { F f = s->t->f; sub_14017dba0(d, f(*c)); }
