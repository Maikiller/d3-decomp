char* sub_1405db520(void);
struct V { virtual void a(); virtual int b(); };
V* sub_140116000(void* p);
int sub_1404a1170(void* p);
int sub_1406ed110(void);
int sub_1406ed9a0(void);
void sub_1406ed840(int a);
void sub_14060d610(void* p);
struct C { virtual void a(); virtual void b(); virtual void c(int x);
    void f(int x); };
extern "C" void sub_1406cca90(C* o, int x)
{
    char* g = sub_1405db520();
    V* v = sub_140116000(g);
    if (!sub_1404a1170(g) && !sub_1406ed110() && !sub_1406ed9a0())
        sub_1406ed840(0x190);
    if (*((char*)o + 0x4c) && !v->b())
        sub_14060d610(v);
    o->c(x);
}
