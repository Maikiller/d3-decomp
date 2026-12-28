extern "C" char* g_141808f30; extern "C" void sub_140af9460(int, void*, void*);
struct S_140b04570 { void* p; void sub_140b04570(void*); };
extern "C" void sub_14098df80(char* o, void* a) {
    if (*(unsigned char*)(o + 0x10) & 1) {
        void* p = *(void**)(o + 0x18);
        if (!p) p = *(void**)(g_141808f30 + 0x18);
        sub_140af9460(1, p, a);
    }
    S_140b04570* s = (S_140b04570*)(o + 8);
    if (s->p && *(__int64*)((char*)s->p + 8)) s->sub_140b04570(a);
}
