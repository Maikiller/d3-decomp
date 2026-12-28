typedef unsigned __int64 u64;
extern "C" void sub_1401204a0(void*);
extern "C" void sub_1401204b0(void*);
struct E { u64 q; void* p; };
extern "C" E* sub_1401a7800(void*, unsigned short);
struct N { unsigned short id; char pad[0xe]; N* next; };
struct R; struct RV { char p[0x2d8]; void (*f)(R*, void*); };
struct R { RV* vt; };
extern "C" char* g_141470d80;
extern "C" R* g_1414720c8;
#pragma section("zz", execute, read)
struct Lock { void* m; __declspec(code_seg("zz")) __forceinline Lock(void* x) : m(x) { sub_1401204a0(m); } __declspec(code_seg("zz")) __forceinline ~Lock() { sub_1401204b0(m); } };
extern "C" void sub_1401a9960()
{
    if (g_141470d80 && *(void**)(g_141470d80 + 0x44c8)) {
        Lock l(g_141470d80 + 0x4588);
        for (N* n = *(N**)(g_141470d80 + 0x44d8); n; ) {
            unsigned short id = n->id;
            n = n->next;
            E* e = sub_1401a7800(*(void**)(g_141470d80 + 0x44c8), id);
            R* r = g_1414720c8;
            void (*fn)(R*, void*) = r->vt->f;
            fn(r, e->p);
        }
    }
}
