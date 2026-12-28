// sub_1400fcea0 (32 bytes) flags: /O2 /TP /GS-
extern char obj[]; extern void ctor(void*); extern char dtor[]; extern void reg(void*);
void sub_1400fcea0(void) { ctor(obj); reg(dtor); }
