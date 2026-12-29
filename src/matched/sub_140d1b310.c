struct Value { int low, high; };
typedef int (*Method)(void *, int, int, int);
struct Object { void sub_140d291e0(); };
int sub_140d1b310(Object *p, volatile Value v) {
    p->sub_140d291e0();
    return (*(Method **)p)[0xd0 / 8](p, v.high, 2, 0);
}
