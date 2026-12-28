extern void (*imp_140fc1890)(void *, int, void *);
extern void (*imp_140fc18a0)(void *, int, void *);
typedef struct { void *a; void *h; } S;
void sub_14010dea0(S *s, void *p)
{
    imp_140fc1890(s->h, 0, p);
}
void sub_14010deb0(S *s, void *p)
{
    if (p) imp_140fc18a0(s->h, 0, p);
}
