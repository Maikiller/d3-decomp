extern void *(*imp_140fc1898)(void *, int, void *, unsigned long long);
typedef struct VT { void *(*alloc)(void *, unsigned long long); void (*release)(void *, void *); } VT;
typedef struct { VT *vt; void *h; } S;
void *sub_14010ded0(S *s, void *p, unsigned long long n)
{
    if (!p) return s->vt->alloc(s, n);
    if (!n) { s->vt->release(s, p); return 0; }
    return imp_140fc1898(s->h, 0, p, n);
}
