// sub_140046610 (32 bytes) flags: /O2 /TP /GS-
extern char obj[]; extern void ctor(void*); extern char dtor[]; extern void reg(void*);
void sub_140046610(void) { ctor(obj); reg(dtor); }
