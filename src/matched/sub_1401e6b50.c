typedef struct T { char n[0x208]; long long a, b; } T;
typedef struct O O; typedef struct V { void *s[0xb8/8]; void (*f)(O*, int); } V;
struct O { V *vt; };
void sub_1401ba4e0(void*, void*, void*); int sub_1401e43b0(void*, T*);
void sub_1401e6b50(O *o, void **s) {
    T t; int i;
    sub_1401ba4e0(&t, s[0], s + 1);
    t.a = 0; t.b = 0;
    i = sub_1401e43b0((char*)o + 0x470, &t);
    if (i >= 0) o->vt->f(o, i);
}
