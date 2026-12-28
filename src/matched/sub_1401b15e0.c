void sub_140174030(void*, void*);
struct N{ void* v; N* prev; N* next; };
struct L{ N* head; N* tail; int count; void* al; };
N* sub_1401b15e0(L* l, N* n){ N* nx=n->next;
 if(nx){ if(n->prev){ nx->prev=n->prev; n->prev->next=n->next; } else { nx->prev=0; l->head=n->next; } }
 else if(n->prev){ n->prev->next=0; l->tail=n->prev; } else { l->tail=0; l->head=0; }
 --l->count; sub_140174030(l->al,n); return nx; }
