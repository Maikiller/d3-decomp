struct Obj { char pad[8]; void (*dtor)(void*); long rc; };
int sub_140120230(long* rc);
void sub_140175470(void* p);
extern const char g_1416f2ac8[];
struct Ref {
    Obj* p;
    __forceinline Ref() : p(0) {}
    __forceinline ~Ref() {
        if (p) {
            Obj* o = p;
            if (!sub_140120230(&o->rc)) { o->dtor((char*)o + 0x18); sub_140175470(o); }
            *(Obj* volatile*)&p = 0;
        }
    }
};
void sub_1406ce540(void* a, void* b, Ref* r, const void* t);
extern "C" void sub_1406ce4e0(void* a, void* b)
{
    Ref r;
    sub_1406ce540(a, b, &r, g_1416f2ac8);
}
