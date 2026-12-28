void sub_140112680(void *);
char sub_1401126e0(void *, void *);
void sub_140111e20(void *);
typedef struct { void *a; void *b; } S;
char sub_140111e70(S *s, void *p)
{
    char r;
    sub_140112680(s);
    r = sub_1401126e0(s, p);
    if (!r) return r;
    s->b = p;
    sub_140111e20(s);
    return 1;
}
