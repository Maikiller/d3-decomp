struct K { void* x; void* y; };
extern "C" void* sub_1401f7cd0(void*, K*); extern "C" void* sub_14010e1b0(void*, K*); extern "C" void* sub_1402c08d0(void*, K*);
extern "C" void sub_140534a70(void*, void*, void*, void*, void*, void*, void*);
extern "C" void sub_140534b00(char* o, void* a, void* b) {
    K k; k.y = a; k.x = b;
    void* r1 = sub_1401f7cd0(o + 8, &k); void* r2 = sub_14010e1b0(o + 0xc, &k); void* r3 = sub_1402c08d0(o + 0x18, &k);
    void* r4 = sub_14010e1b0(o + 0x20, &k); void* r5 = sub_14010e1b0(o + 0x30, &k);
    sub_140534a70(*(void**)o, sub_14010e1b0(o + 0x38, &k), r5, r4, r3, r2, r1);
}
