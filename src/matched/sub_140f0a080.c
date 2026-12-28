extern "C" char* g_1418721a8; extern "C" void sub_140af9460(int, void*, void*);
struct S_140b04570 { void* p; void sub_140b04570(void*); };
extern "C" void sub_140f0a080(char* o, void* a) {
    if (*(unsigned char*)(o + 0x10) & 1) {
        void* p = *(void**)(o + 0x18);
        if (!p) p = *(void**)(g_1418721a8 + 0x18);
        sub_140af9460(12, p, a);
    }
    S_140b04570* s = (S_140b04570*)(o + 8);
    if (s->p && *(__int64*)((char*)s->p + 8)) s->sub_140b04570(a);
}
