void sub_14017fa50(void* p, int n); void sub_1408c6d00(void*);
struct sub_140172f30{ void* a; ~sub_140172f30(); };
struct sub_140173530{ void* a; ~sub_140173530(); };
struct H{ void* p; void clear(){ sub_14017fa50(this,0); } ~H(){ p=0; } };
struct K : H { void* q; sub_140172f30 a; char pad[0x20]; ~K(){ clear(); } };
struct L{ K k; };
struct sub_1408c6cb0{ char c[0x10]; L l; sub_140173530 m; ~sub_1408c6cb0(); };
sub_1408c6cb0::~sub_1408c6cb0(){ sub_1408c6d00(this); }
