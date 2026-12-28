typedef struct O O;
typedef struct { char p0[0x48]; void (*f48)(O*, void*, int, int); char p1[0x330 - 0x50]; int (*idx)(O*); } VT;
struct O { VT* vt; };
typedef struct { char p[0x228]; char* m; char r[0x238-0x230]; } M;
typedef struct { char p[0x30a0]; } E;
void sub_140393590(O* t, char* m, int n)
{
    E* a = &((E*)t)[t->vt->idx(t)];
    M* p = &(*(M**)(m + 0x20))[n];
    char* e = (char*)a;
    void* tex = *(void**)(p->m + 0x690);
    if (tex && tex != *(void**)(e + 0x2f8)) {
        O* o;
        *(void**)(e + 0x2f8) = tex;
        *(void**)(e + 0x3370) = *(void**)(p->m + 0x110);
        o = *(O**)(e + 0x908);
        o->vt->f48(o, tex, 0, 0);
    }
}
