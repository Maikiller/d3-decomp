// sub_1406ecc20 (32 bytes) flags: /O2 /TP /GS-
#pragma pack(push,4)
struct S { int a; __int64 b, c; };
#pragma pack(pop)
int g();
void sub_1406ecc20(S* s) { s->a = g(); s->b = 0; s->c = 0; }
