struct S{void* a; void (*f)(void*); void* c;};
void sub_140b7ff30(struct S* s){ s->f(s->c); }
