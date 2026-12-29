extern "C" char *g_14166ea48;
extern "C" const char *g_14103dc60[];
struct Buf { char d[0x210]; };
extern "C" void sub_1401ba430(Buf *, void *, const char *);
extern "C" int sub_14019cd20(Buf *);
struct O;
typedef void (*F)(O *, int);
extern "C" O *sub_140197f10(Buf *);
struct O { F *vt; };
extern "C" void sub_14028f940(int id)
{
    char *g = g_14166ea48;
    if (g) {
        Buf b;
        sub_1401ba430(&b, g + 0x428, g_14103dc60[id]);
        if (sub_14019cd20(&b)) {
            O *o = sub_140197f10(&b);
            o->vt[0x128 / 8](o, 0);
        }
    }
}
