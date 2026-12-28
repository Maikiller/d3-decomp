static __forceinline bool has(unsigned x, int i) { return (x >> i) & 1; }
extern "C" void sub_140af93d0(int, void*, void*); extern "C" void sub_140af93d0(int, void*, void*);
struct S_140b04570 { void* p; void sub_140b04570(void*); };
extern "C" void sub_1408976a0(char* o, void* a) {
    if (*(unsigned char*)(o + 0x10) & 1) sub_140af93d0(1, *(void**)(o + 0x18), a);
    if (has(*(unsigned*)(o + 0x10), 1)) sub_140af93d0(2, *(void**)(o + 0x20), a);
    if (has(*(unsigned*)(o + 0x10), 2)) sub_140af93d0(3, *(void**)(o + 0x28), a);
    S_140b04570* s = (S_140b04570*)(o + 8);
    if (s->p && *(__int64*)((char*)s->p + 8)) s->sub_140b04570(a);
}
