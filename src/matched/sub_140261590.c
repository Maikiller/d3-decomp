// sub_140261590 (32 bytes) flags: /O2 /TP /GS-
int* a(void*);
int sub_140261590(void* x) { int* p = a(x); if (!p) return -1; return p[3]; }
