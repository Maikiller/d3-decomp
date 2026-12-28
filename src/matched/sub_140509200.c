typedef unsigned __int64 u64;
typedef struct { char d[0xe8]; } E;
typedef struct { char p[0x30]; E *items; u64 n; char p2[0x20]; } G;
typedef struct { char p[0xa70]; G *g; u64 n; } O;
void sub_140506c30(O *o, E *e);
void sub_140509200(O *o)
{
    unsigned i, j;
    for (i = 0; i < o->n; i++)
        for (j = 0; j < o->g[i].n; j++)
            sub_140506c30(o, &o->g[i].items[j]);
}
