__declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long g_141707b10;
typedef struct O O;
typedef struct { char p[0x58]; int (*id)(O*); } VT;
struct O { VT* vt; };
void* sub_1401c47b0(void*, int);
void sub_140776b40(void*, int, int, int, int, float, int, float);
void sub_1404e2930(O* t, int a, float f)
{
    int id = t->vt->id(t);
    if (id != -1) {
        char** p = *(char***)TlsGetValue(g_141707b10);
        void** q = *(void***)(*p + 0x198);
        if (q) {
            void* o = sub_1401c47b0(*q, id);
            if (o)
                sub_140776b40(o, a, -1, 0, 3, 0.0f, 0, f);
        }
    }
}
