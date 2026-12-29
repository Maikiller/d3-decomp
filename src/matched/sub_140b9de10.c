#include <new>
struct Allocator { void (**vt)(Allocator *,void *); };
extern "C" {
extern Allocator g_1414124c8;
extern void *(*g_1414124d0)(void *,int,int,int,bool,char *,int);
extern void *g_1414124d8;
extern char g_140fc6ead[], g_1411747f0[];
bool sub_140bc8c00(void *,void *,int);
}
struct sub_140bc8ba0 {
    void (**vt)(void *,int);
    char state[0x58];
    sub_140bc8ba0(Allocator *);
    ~sub_140bc8ba0();
};
struct sub_140b7b7e0 {
    char data[0x18];
    sub_140b7b7e0(Allocator *);
    ~sub_140b7b7e0();
};
struct State {
    void *a; int b;
    void *c; int d;
    void *e; int f;
    void *g;
    State() : a(0), b(0), c(0), d(0), e(0), f(0), g(0) {}
};
struct Base : sub_140bc8ba0 {
    Base() : sub_140bc8ba0(&g_1414124c8) { vt = (void (**)(void *,int))g_1411747f0; }
};
struct Task : Base {
    sub_140b7b7e0 a,b;
    State state;
    void *owner;
    Task() : a(&g_1414124c8),b(&g_1414124c8)
    {
        owner = 0;
    }
};
extern "C" State *sub_140b9de10(void *ctx,int n)
{
    auto allocate = g_1414124d0;
    void *mem = allocate(g_1414124d8,0,0xd0,0x8,true,g_140fc6ead,0);
    Task *p = new(mem) Task;
    if (!sub_140bc8c00(p,ctx,n)) {
        p->vt[0](p,0);
        g_1414124c8.vt[7](&g_1414124c8,p);
        return 0;
    }
    return &p->state;
}
