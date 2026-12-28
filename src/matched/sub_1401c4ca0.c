// sub_1401c4ca0 (32 bytes) flags: /O2 /TP /GS-
int* a(void*);
int sub_1401c4ca0(void* x) { int* p = a(x); if (!p) return -1; return p[1]; }
