struct A{char p0[0x18]; char* a; char* b; char p1[8]; char e; char f;};
int sub_140c98d10(struct A* s, char* a, char* b, char e){ if(a && b && b < a) return 0x1f; s->a = a; s->b = b; s->f = 0; if(e) s->e = 1; return 0; }
