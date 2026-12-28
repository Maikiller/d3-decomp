typedef struct { char *p; unsigned long long n; } S;
char *sub_1401e4390(char *, char *, void *);
int sub_1401e4380(char *, char *);
int sub_1401e43b0(S *s, void *k)
{
    char *b = s->p;
    char *e = b + s->n * 0x218;
    char *r = sub_1401e4390(b, e, k);
    if (r != e) return sub_1401e4380(b, r);
    return -1;
}
