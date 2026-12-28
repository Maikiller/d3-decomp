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
void sub_1401203a0(long* rc);
struct Ref {
    Obj* p;
    __forceinline Ref(const Ref& o) : p(o.p) { if (p) sub_1401203a0(&p->rc); }
    __forceinline ~Ref() { release(p); }
};
#pragma code_seg()
void sub_140613a30(void* a, void* b, Ref r, char f);
extern "C" void sub_140613d90(void* a, void* b, Ref r)
{
    sub_140613a30(a, b, r, 1);
}
