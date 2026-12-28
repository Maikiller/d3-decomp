// sub_140124b00 (32 bytes) flags: /O2 /TP /GS-
int g(int);
int sub_140124b00(int n) { if (!n) return 1; return g(n-1) + 1; }
