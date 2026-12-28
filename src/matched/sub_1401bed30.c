void sub_140174030(void*, void*);
struct N{ void* v; N* prev; N* next; };
struct I{ N* head; N* tail; int count; void* al; void clear(){ while(count){ N* n=head; head=n->next; if(!head) tail=0; else head->prev=0; --count; sub_140174030(al,n); } } ~I(){ clear(); } };
struct sub_1401bed30{ I i; ~sub_1401bed30(); };
sub_1401bed30::~sub_1401bed30(){}
