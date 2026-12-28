static __forceinline bool has(unsigned x, int i) { return (x >> i) & 1; }
extern "C" char* g_141808b40; extern "C" void sub_140af9630(int, void*, void*); extern "C" void sub_140af9460(int, void*, void*);
struct S_140b04570 { void* p; void sub_140b04570(void*); };
extern "C" void sub_140970550(char* o, void* a) {
    if (*(unsigned char*)(o + 0x10) & 1) sub_140af9630(1, *(void**)(o + 0x18), a);
    if (has(*(unsigned*)(o + 0x10), 1)) { void* p = *(void**)(o + 0x20); if (!p) p = *(void**)(g_141808b40 + 0x20); sub_140af9460(2, p, a); }
    S_140b04570* s = (S_140b04570*)(o + 8);
    if (s->p && *(__int64*)((char*)s->p + 8)) s->sub_140b04570(a);
}
