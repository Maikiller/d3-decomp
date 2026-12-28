// sub_140367b00 (32 bytes) flags: /O2 /TP /GS-
int* g(void*, int);
int sub_140367b00(void* a) { int* p = g(a, -1); return p ? p[2] : 0; }
