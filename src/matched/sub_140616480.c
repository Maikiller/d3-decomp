struct A { char b[0x10]; A(void* p); ~A(); };
struct B { char b[0x90]; };
void sub_140630130(B* b, void* p);
int sub_1406dba40(A* a);
void sub_140531830(void* a, void* b);
struct C { char pad[0x18]; void* p; };
struct Out { C* p; char pad[0x28]; Out() {} };
struct F { void find(Out* r, void* name); };
extern "C" int sub_140616480(char* o, char* b)
{
    Out out;
    A a(*(void**)(o + 0x30));
    B bb;
    sub_140630130(&bb, o + 0x7dc);
    if (sub_1406dba40(&a)) {
        ((F*)((char*)&bb + 0x38))->find(&out, o + 0x7dc);
        if (out.p) {
            if (b != out.p->p) sub_140531830(b, out.p->p);
            return 1;
        }
    }
    return 0;
}
