void sub_140e3de50(void*);
struct S { char p[0x1000]; void* b; };
void f(S* s) noexcept { if(s->b!=(void*)s) sub_140e3de50(s->b); }
