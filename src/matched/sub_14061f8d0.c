typedef int (*f1)(void*);
char* sub_1405db520(void);
void* sub_140608970(void* p);
void sub_14095a2d0(void* s);
struct Str { char b[0x30]; ~Str(); };
struct Src { Str name(); };
char* sub_140e053e0(void* a, Str* s, int z);
extern "C" int sub_14061f8d0(void** o)
{
    int r = (*(f1**)o)[1](o);
    if (r) {
        void* g = sub_140608970(*(void**)(sub_1405db520() + 0x430));
        Str s = ((Src*)o)->name();
        r = *(unsigned __int64*)(sub_140e053e0(g, &s, 0) + 0x10) > 0;
    }
    return r;
}
