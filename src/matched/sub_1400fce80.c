// sub_1400fce80 (32 bytes) flags: /O2 /TP /GS-
extern char obj[]; extern void ctor(void*); extern char dtor[]; extern void reg(void*);
void sub_1400fce80(void) { ctor(obj); reg(dtor); }
