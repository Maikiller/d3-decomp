struct N{struct N* next; void* prev; char* obj;};
struct S{char p[0x28]; struct N list;};
int sub_140c8fa10(struct S* s, int* o){ struct N* n; if(!o) return 0x1f; n = s->list.next; *o = 0; while(n != &s->list){ *o += *(int*)(n->obj + 0x138); n = n->next; } return 0; }
