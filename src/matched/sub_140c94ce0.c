struct A{char p[0x40]; void* a; void* b; char c;};
int sub_140c94ce0(struct A* s, void** x, void** y, char* z){ if(x) *x = s->a; if(y) *y = s->b; if(z) *z = s->c; return 0; }
