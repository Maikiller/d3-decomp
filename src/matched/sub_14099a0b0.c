static __forceinline bool has(unsigned x, int i) { return (x >> i) & 1; }
extern "C" char* g_141809140; extern "C" void sub_140af9460(int, void*, void*);
struct S_140b04570 { void* p; void sub_140b04570(void*); };
extern "C" void sub_14099a0b0(char* o, void* a) {
    if (*(unsigned char*)(o + 0x10) & 1) { void* p = *(void**)(o + 0x18); if (!p) p = *(void**)(g_141809140 + 0x18); sub_140af9460(1, p, a); }
    if (has(*(unsigned*)(o + 0x10), 1)) { void* p = *(void**)(o + 0x20); if (!p) p = *(void**)(g_141809140 + 0x20); sub_140af9460(2, p, a); }
    if (has(*(unsigned*)(o + 0x10), 2)) { void* p = *(void**)(o + 0x28); if (!p) p = *(void**)(g_141809140 + 0x28); sub_140af9460(3, p, a); }
    S_140b04570* s = (S_140b04570*)(o + 8);
    if (s->p && *(__int64*)((char*)s->p + 8)) s->sub_140b04570(a);
}
