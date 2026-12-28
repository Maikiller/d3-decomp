extern int g_a, g_b;
struct O;
struct Reg { char pad[0xe0]; O **arr; };
struct W { char pad[0x1c8]; Reg *reg; };
struct WM { W *getw(int id); };
struct Mgr { char pad[0xa20]; WM *wm; };
extern Mgr *g_mgr;
static __forceinline W *world(int id) {
    if (id == g_a) id = g_b;
    return g_mgr->wm->getw(id);
}
#pragma code_seg(".text$zz")
struct Base { virtual ~Base() {} };
struct O : Base { int id; int idx; virtual ~O(); };
#pragma code_seg()
O::~O() {
    if (idx != -1) {
        Reg *r = world(id)->reg;
        if (r->arr[idx] == this) r->arr[idx] = 0;
    }
}
