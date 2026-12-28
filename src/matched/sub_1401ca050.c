// sub_1401ca050 (32 bytes) flags: /O2 /TP /GS-
unsigned* a(void*);
int sub_1401ca050(void* x) { unsigned* p = a(x); if (!p) return 0; return (*p >> 3) & 1; }
