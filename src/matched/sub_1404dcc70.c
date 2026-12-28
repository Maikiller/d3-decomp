// sub_1404dcc70 (30 bytes) flags: /O2 /GS- /EHsc /TP
void sub_140e3de50(void*);
struct S { char p[0x100]; void* b; };
void f(S* s) noexcept { if(s->b!=(void*)s) sub_140e3de50(s->b); }
