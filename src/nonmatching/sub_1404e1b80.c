__declspec(dllimport) void *__stdcall TlsGetValue(unsigned long);
typedef struct { char p[0x1d8]; int id; } S;
typedef struct { char p[0xa20]; void *mgr; } W;
typedef struct { char p0[0x88]; int uid; char p1[0xe0-0x8c]; float spd; char p2[0xf0-0xe4]; int map; char p3[0x1b8-0xf4]; int px, py; float pz; } O;
typedef struct { int x, y; float z; int map; } P;
extern W *volatile g_1416f5250;
extern int g_1413efe10, g_1413efe14;
extern unsigned long g_141707b10;
O *sub_1401ba7f0(void *, int);
void *sub_1401c47b0(void *, int);
typedef float (*FN)(S *, int);
void sub_1404e1b80(S *s, P *out, float *fo, int a)
{
    W *w = g_1416f5250;
    int id = s->id;
    O *o;
    int uid;
    if (id == g_1413efe10) id = g_1413efe14;
    o = sub_1401ba7f0(w->mgr, id);
    uid = o->uid;
    if (uid != -1) {
        void **c = *(void ***)(*(char **)(*(char **)TlsGetValue(g_141707b10)) + 0x198);
        if (c) {
            char *u = sub_1401c47b0(*c, uid);
            if (u) {
                out->map = *(int *)(u + 0x118);
                out->x = *(int *)(u + 0xd8);
                out->y = *(int *)(u + 0xdc);
                out->z = *(float *)(u + 0xe0);
                goto done;
            }
        }
    }
    out->map = o->map;
    out->x = o->px;
    out->y = o->py;
    out->z = o->pz;
done:
    *fo = (*(FN **)s)[9](s, a);
}
