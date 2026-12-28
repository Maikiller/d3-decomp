typedef struct { int id; char name[0x40]; } E;
typedef struct { char pad[0x28]; E *p; int pad2; unsigned int size; } H;
extern int sub_140701fe0(int n);
extern H *sub_1406fe1c0(void *g, int a, int b);
extern void sub_1406ff870(void *g, H **h);
extern void *qword_141781f90;
extern char byte_14104d810[];
extern char byte_1410ae1e8[];
extern char byte_141048f48[];

static __forceinline void rel(H *h) { sub_1406ff870(qword_141781f90, &h); }

char *sub_140782430(int id)
{
    H *h;
    char *r;
    int i, n;
    if (id == -1)
        return byte_14104d810;
    if ((unsigned)(id - 100000) <= 99999)
        return byte_1410ae1e8;
    h = sub_1406fe1c0(qword_141781f90, sub_140701fe0(0), 0);
    r = byte_141048f48;
    n = h->size / sizeof(E);
    for (i = 0; i < n; i++) {
        if (h->p[i].id == id) {
            r = h->p[i].name;
            break;
        }
    }
    rel(h);
    return r;
}
