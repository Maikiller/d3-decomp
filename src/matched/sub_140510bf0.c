typedef struct R R;
struct V { void *pad[0x118 / 8]; void *(*f118)(R *, void *); };
struct R { struct V *vt; char pad[0x1cac]; int f; };
extern R *sub_140197de0(void *p);

void *sub_140510bf0(char *p, void *a)
{
    R *r = sub_140197de0(p + 0x238);
    if (r->f == 0)
        return 0;
    return r->vt->f118(r, a);
}
