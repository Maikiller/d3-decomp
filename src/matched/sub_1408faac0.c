typedef struct Obj Obj;
struct Obj { void (**vt)(Obj *,void *); };
extern Obj *g_141807e90;
extern volatile char g_141807e9a;
extern void *g_141807ea0;
void sub_1408faac0(void) {
    if (g_141807ea0 && g_141807e9a) {
        g_141807e90->vt[2](g_141807e90,g_141807ea0);
        g_141807ea0 = 0;
    }
}
