typedef struct V V; typedef struct O { V *vt; } O;
struct V { void (*d)(O *, int); };
typedef struct { void *vt; char p[0x20 - 8]; O *o; } S;
extern void *vt_140fe86a8[];
void sub_140175470(void *, unsigned long long);
S *sub_1401d3af0(S *s, unsigned f)
{
    s->vt = vt_140fe86a8;
    if (s->o) s->o->vt->d(s->o, 5);
    s->o = 0;
    if (f & 1) sub_140175470(s, 0x30);
    return s;
}
