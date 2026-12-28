typedef struct { char p[0x10]; char *end; char *cur; } Rd;
extern void sub_14018a0d0(Rd *, unsigned, __int64);
typedef struct { char p[0x4c]; short n; } T;
int sub_1406f8ea0(void *a, unsigned char *v, T *t, Rd *r)
{
    __int64 n = t->n;
    if (r->cur + n > r->end) return 0;
    sub_14018a0d0(r, *v, n);
    return 1;
}
