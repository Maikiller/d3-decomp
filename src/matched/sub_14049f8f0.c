extern "C" { void sub_1404a32e0(void*,void*); void sub_140173530(void*); }
struct N{ char p[0x18]; N *prev; N *next; };
struct M{ char p[8]; ~M(){ sub_140173530(this); } };
struct S{ N *head; N *tail; int n; char pad[0xc]; M m; ~S(); };
S::~S(){ while(n){ N *x=head; head=x->next; if(!head) tail=0; else head->prev=0; sub_1404a32e0(this,x); } }
