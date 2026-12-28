// sub_140c07430 (32 bytes) flags: /O2 /TP /GS-
void* a(); void* b(void*);
void sub_140c07430(void** o) { o[1] = b(a()); }
