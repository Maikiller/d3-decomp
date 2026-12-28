static __forceinline bool has(unsigned x, int i) { return (x >> i) & 1; }
extern "C" void sub_140af9260(int, int, void*); extern "C" void sub_140af9710(int, int, void*);
struct S_140b04570 { void* p; void sub_140b04570(void*); };
extern "C" void sub_140729a20(char* o, void* a) {
    if (*(unsigned char*)(o + 0x10) & 1) sub_140af9260(1, *(int*)(o + 0x18), a);
    if (has(*(unsigned*)(o + 0x10), 1)) sub_140af9710(2, *(int*)(o + 0x1c), a);
    if (has(*(unsigned*)(o + 0x10), 2)) sub_140af9260(3, *(int*)(o + 0x20), a);
    if (has(*(unsigned*)(o + 0x10), 3)) sub_140af9710(4, *(int*)(o + 0x24), a);
    S_140b04570* s = (S_140b04570*)(o + 8);
    if (s->p && *(__int64*)((char*)s->p + 8)) s->sub_140b04570(a);
}
