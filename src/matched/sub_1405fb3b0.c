struct Str { char b[0xb0]; Str(); ~Str(); };
typedef void (*f7)(void*, int, void*);
void* sub_140861240(Str* s);
void sub_140861590(Str* s);
struct Fn { f7 fn; };
struct D { Fn* p; __forceinline void call(void* arg) { void* o = (char*)p + 0x18; (p ? p->fn : (f7)0)(o, 0, arg); } };
struct T { char b[0xb0]; T(); ~T(); };
extern "C" void sub_1405fb3b0(char* o, D* d)
{
    if (*(int*)(o + 0x200)) {
        d->call(o + 0x158);
    } else {
        d->call(&T());
    }
}
