// sub_140dbcb70 (32 bytes) flags: /O2 /TP /GS-
int g(void*, int);
int sub_140dbcb70(void* a) { int x = g(a, 6); int s = x >> 1, m = -(x & 1); return (s + m) ^ m; }
