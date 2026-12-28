typedef struct O { char p[0x10]; unsigned f; char q[4]; struct O *t; } O;
typedef struct { O **p; } It;
typedef struct { int **p; } Pr;
extern char *gdef;
static __forceinline int has(const O *o, int s) { return (o->f >> s) & 1; }
It *sub_1406abea0(It *ret, O **first, O **last, Pr pr)
{
    for (; first != last; ++first) {
        O *o = *first;
        if (has(o, 1) && has(o, 0)) {
            O *t = o->t;
            if (((t ? t : *(O **)(gdef + 0x18))->f & 1) &&
                *(int *)((char *)(t ? t : *(O **)(gdef + 0x18)) + 0x18) == **pr.p)
                break;
        }
    }
    ret->p = first;
    return ret;
}
