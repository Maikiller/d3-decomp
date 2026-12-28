typedef struct { char *p; unsigned long long n; } S;
char *sub_140193130(char *, char *, void *);
int sub_140193120(char *, char *);
int sub_1401932f0(S *s, void *k)
{
    char *b = s->p;
    char *e = b + s->n * 0x208;
    char *r = sub_140193130(b, e, k);
    if (r != e) return sub_140193120(b, r);
    return -1;
}
