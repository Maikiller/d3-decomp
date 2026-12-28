// sub_140046bd0 (32 bytes) flags: /O2 /TP /GS-
char* a(); void b(void*, void*, void*); extern char obj[];
void sub_140046bd0() { char* p = a(); b(obj, *(void**)p, p+8); }
