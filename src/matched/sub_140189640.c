struct S { char pad0[8]; void *b; char p1[0x20]; int x30; char p2[0xc]; int x40; char p3[4]; int x48; char p4[0x30]; char name[0x40]; };
extern void sub_140189920(struct S *);
extern void sub_14010fb00(char *, const char *, int);
struct S *sub_140189640(struct S *s, void *b, const char *name)
{
    sub_140189920(s);
    if (name) sub_14010fb00(s->name, name, 0x40);
    s->b = b;
    s->x30 = 1;
    s->x48 = -1;
    s->x40 = -1;
    return s;
}
