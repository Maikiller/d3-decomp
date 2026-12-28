extern "C" { void sub_140533d30(void*,void*); void sub_140173530(void*); }
struct N{ char p[0x58]; N *prev; N *next; };
struct M{ char p[8]; ~M(){ sub_140173530(this); } };
struct S{ N *head; N *tail; int n; char pad[0xc]; M m; ~S(); };
S::~S(){ while(n){ N *x=head; head=x->next; if(!head) tail=0; else head->prev=0; sub_140533d30(this,x); } }
