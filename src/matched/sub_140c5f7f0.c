struct A{char p[0x10]; void* a; void* b;};
int sub_140c5f7f0(struct A* a){ a->b = a->a; return 0; }
