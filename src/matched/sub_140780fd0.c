typedef struct { int id; char name[0x40]; } E;
typedef struct { E *p; int pad; unsigned int size; } V;
typedef struct { char pad[0x10]; V *v; } H;
extern int sub_140701fe0(int n);
extern H *sub_1406fe1c0(void *g, int a, int b);
extern void sub_1406ff870(void *g, H **h);
extern void *qword_141781f90;
extern char byte_14104d810[];
extern char byte_1410ae1d8[];

static __forceinline void rel(H *h) { sub_1406ff870(qword_141781f90, &h); }

char *sub_140780fd0(int id)
{
    H *h;
    V *v;
    char *r;
    int i, n;
    if (id == -1)
        return byte_14104d810;
    h = sub_1406fe1c0(qword_141781f90, sub_140701fe0(0), 0);
    r = byte_1410ae1d8;
    v = h->v;
    n = v->size / sizeof(E);
    for (i = 0; i < n; i++) {
        if (v->p[i].id == id) {
            r = v->p[i].name;
            break;
        }
    }
    rel(h);
    return r;
}
