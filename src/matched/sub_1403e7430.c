extern "C" { extern char g_1414e1060; char **sub_140198140(void *); void sub_14017db80(void *); void *sub_14017dce0(void *); void sub_14036e300(void *, int); }
struct Temp { char data[0x18]; ~Temp() { sub_14017db80(this); } };
Temp sub_1401fbaf0(int);
typedef void (*Method)(void *, void *, int);
static __forceinline void Call(Method m, void *o, void *s, int f = 0) { m(o, s, f); }
extern "C" void sub_1403e7430(void *p, int id)
{
    char **obj = sub_140198140(&g_1414e1060);
    Method m = *(Method *)(*obj + 0x120);
    Call(m, obj, sub_14017dce0(&sub_1401fbaf0(id)));
    sub_14036e300(p, id);
}
