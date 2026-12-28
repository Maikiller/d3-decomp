typedef struct V V; typedef struct { V *vt; } O;
struct V { void *f[41]; void (*m)(O *, int, int, int); };
int sub_140268db0(void *); int sub_14019cd20(void *); O *sub_140197c40(void *);
void sub_140268960(char *a)
{
    if (sub_140268db0(a) && sub_14019cd20(a + 0xc90)) {
        O *o = sub_140197c40(a + 0xc90);
        o->vt->m(o, 1, 0, 0);
    }
}
