#pragma code_seg(".x")
struct R { void *o; void *ref; __forceinline ~R(); };
extern void Rel(void *);
__forceinline R::~R() { if (ref) Rel(ref); }
extern R Get(void *);
extern int Do(void *, void *, void *, void *);
#pragma code_seg()
int sub_1409253e0(void *a, void *b, void *c, void *d)
{
    R r = Get(a);
    if (r.o) return Do(r.o, b, c, d);
    return 0x3f4;
}
