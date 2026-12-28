extern "C" { int sub_140120230(void*); void sub_140175470(void*); }
struct N{ char p[8]; void (*fn)(void*); };
struct P{ N *n; ~P(){ if(n){ if(!sub_140120230((char*)n+0x10)){ N *q=n; q->fn((char*)q+0x18); sub_140175470(q); } n=0; } } };
struct S{ char p[0x18]; P m; ~S(); };
S::~S(){}
