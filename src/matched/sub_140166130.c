typedef unsigned __int64 u64;
typedef __int64 s64;
typedef struct N { char p[0x30]; double v; char q[0x30]; double m; } N;
typedef struct { char p[0x18]; void *end; } T;
typedef struct V { struct Vt *vt; } V;
struct Vt { void *f[5]; void (*g)(V *); };
typedef struct { void *a; V *obj; char ev[8]; unsigned char flag; char p0[0xf]; char s[0x18]; u64 cap; char p1[0x20]; T *t; s64 start; } S;
extern void sub_140167d90(T *);
extern void sub_1401674e0(T *, N **, const char *);
extern s64 sub_14011fec0(void);
extern void sub_140165a80(void *, double *);
extern void sub_140167f70(T *);
extern void sub_140120350(void *);
void sub_140166130(S *s)
{
    N *n;
    const char *name;
    sub_140167d90(s->t);
    name = s->s;
    if (s->cap > 0xf) name = *(const char **)name;
    sub_1401674e0(s->t, &n, name);
    {
        if (n != s->t->end) {
            N *e = n;
            double d = (double)(u64)(sub_14011fec0() + (1 - s->start));
            sub_140165a80((char *)e + 0x20, &d);
            if (e->v > e->m) e->m = e->v;
        }
    }
    sub_140167f70(s->t);
    if (s->flag) {
        sub_140120350(s->ev);
        s->obj->vt->g(s->obj);
    }
}
