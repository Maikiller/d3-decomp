// sub_140109ee0 (32 bytes) flags: /O2 /TP /GS-
extern char obj[]; extern void ctor(void*); extern char dtor[]; extern void reg(void*);
void sub_140109ee0(void) { ctor(obj); reg(dtor); }
