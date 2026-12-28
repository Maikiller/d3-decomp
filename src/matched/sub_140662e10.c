struct Obj { char pad[8]; void (*dtor)(void*); long rc; };
int sub_140120230(long* rc);
void sub_140175470(void* p);
#pragma code_seg(".text$zz")
static __forceinline void release(Obj*& p) {
    if (p) {
        if (!sub_140120230(&p->rc)) { Obj* o = p; o->dtor((char*)o + 0x18); sub_140175470(o); }
        *(Obj* volatile*)&p = 0;
    }
}
struct Ref { Obj* p; char pad[0x10]; __forceinline Ref() {} __forceinline ~Ref() { release(p); } };
#pragma code_seg()
struct It { void* a; void* b; };
typedef void (*cb)(bool, Ref*);
struct Set { char pad[0x18]; __int64 n; cb f; __forceinline void notify(bool g, Ref* r) { if (f) f(g, r); } };
void sub_140219450(Set* s, It* out, Ref* r);
char* sub_1405db520(void);
struct G { char pad[0x2e8]; Set set; };
void sub_140661f00(Ref* r, void** k);
extern "C" void sub_140662e10(void* o)
{
    Set* s = &((G*)sub_1405db520())->set;
    Ref r;
    void* k = o;
    sub_140661f00(&r, &k);
    __int64 n = s->n;
    It it;
    sub_140219450(s, &it, &r);
    if (s->n != n) s->notify((unsigned __int64)s->n > (unsigned __int64)n, &r);
}
