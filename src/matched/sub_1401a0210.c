// sub_1401a0210 (32 bytes) flags: /O2 /TP /GS-
void* a(); void b(void*); extern int flag;
void sub_1401a0210() { b(a()); flag = 1; }
