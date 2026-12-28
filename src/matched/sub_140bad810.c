extern "C" void sub_140badd90(void*, int);
struct S { int* a; char* e; int* b; int x[3]; };
extern "C" char* sub_140bad810(char* o, unsigned key) {
    unsigned n = *(unsigned*)(o + 0x24);
    unsigned cap = *(unsigned*)(o + 0x28);
    if (n == cap) sub_140badd90(o, cap * 2);
    (*(int**)(o + 0x10))[n] = (*(int**)o)[key];
    (*(int**)o)[key] = n;
    ++*(int*)(o + 0x24);
    return *(char**)(o + 8) + (unsigned __int64)n * 24;
}
