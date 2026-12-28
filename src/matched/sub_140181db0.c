typedef struct O { void (**vt)(struct O*); char p[0x28]; unsigned int f; } O;
unsigned int sub_140181db0(O *o)
{
    if (!(o->f & 2))
        o->vt[15](o);
    return (o->f >> 4) & 1;
}
