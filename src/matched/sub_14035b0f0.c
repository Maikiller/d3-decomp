void sub_14017fa50(void* p, int n); void sub_14035ca20(void*);
struct sub_140172f30{ void* a; ~sub_140172f30(); };
struct sub_140173530{ void* a; ~sub_140173530(); };
struct H{ void* p; void clear(){ sub_14017fa50(this,0); } ~H(){ p=0; } };
struct K : H { void* q; sub_140172f30 a; char pad[0x20]; ~K(){ clear(); } };
struct L{ K k; };
struct sub_14035b0f0{ char c[0x10]; L l; sub_140173530 m; ~sub_14035b0f0(); };
sub_14035b0f0::~sub_14035b0f0(){ sub_14035ca20(this); }
