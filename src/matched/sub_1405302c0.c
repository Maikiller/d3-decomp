void sub_1402a2330(void *, unsigned int);
void sub_14017db80(void *) throw();
struct V { int **data; unsigned long long n; };
extern V g_1416c9260;
#pragma code_seg(".x")
struct N { char p[8]; __forceinline ~N() { sub_14017db80(this); } };
struct M { char p[8]; N n; };
#pragma code_seg()
struct A { virtual void v(); char pad[0x208]; M m; char pad2[0x420]; int id; ~A(); };
A::~A()
{
    for (unsigned int i = 0; i < g_1416c9260.n; i++) {
        if (*g_1416c9260.data[i] == id) { sub_1402a2330(&g_1416c9260, i); break; }
    }
}
