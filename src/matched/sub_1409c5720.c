// sub_1409c5720 (30 bytes) flags: /O2 /GS- /TP
struct S { char p[0x10]; __int64 a; __int64 b; };
void sub_140721b00(S*);
void f(S* s){ sub_140721b00(s); s->a=0; s->b=0; }
