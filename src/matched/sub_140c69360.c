struct X{int a[4];};
struct E{int type; union{int i; struct X x;} v;};
struct T{char p[0x80]; struct E e[24]; int n;};
int sub_140c69360(const char* p, int off, struct T* s){ int i = s->n; if(i < 24){ s->e[i].type = 28; s->e[i].v.x = *(const struct X*)(p + off); s->n++; } return 0; }
