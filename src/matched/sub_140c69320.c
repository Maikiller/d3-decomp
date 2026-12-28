struct X{int a[4];};
struct E{int type; union{int i; struct X x;} v;};
struct T{char p[0x80]; struct E e[24]; int n;};
int sub_140c69320(const char* p, int off, struct T* s){ int i = s->n; if(i < 24){ s->e[i].type = 1; s->e[i].v.i = *(const int*)(p + off); s->n++; } return 0; }
