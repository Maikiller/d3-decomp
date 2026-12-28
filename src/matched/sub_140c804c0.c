struct A{char p[0x1182c]; int a; int b;};
int sub_140c804c0(struct A* s, int a, int b){ if(a && (unsigned)b <= 8 && (b == 1 || b == 2 || b == 4 || b == 8)){ s->a = a; s->b = b; return 0; } return 0x1f; }
