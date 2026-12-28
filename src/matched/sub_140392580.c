struct O;
struct VT { char pad[0x330]; int (*idx)(struct O*); };
struct O { struct VT* vt; };
void sub_140392b60(void*);
typedef struct { char p[0x76c]; int m; char r[0x30a0-0x770]; } E;
void sub_140392580(struct O* t, int a)
{
    int i = t->vt->idx(t);
    sub_140392b60((char*)&((E*)t)[i] + 0x2e0);
    switch (a) {
    case 1: default: ((E*)t)[i].m = 1; break;
    case 2: ((E*)t)[i].m = 3; break;
    case 3: ((E*)t)[i].m = 2; break;
    }
}
