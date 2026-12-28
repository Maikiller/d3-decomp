void sub_1403b6090(void* p, int n); void sub_140285650(void*);
struct sub_140172f30{ void* a; ~sub_140172f30(); };
struct sub_140173530{ void* a; ~sub_140173530(); };
struct H{ void* p; void clear(){ sub_1403b6090(this,0); } ~H(){ p=0; } };
struct K : H { void* q; sub_140172f30 a; char pad[0x20]; ~K(){ clear(); } };
struct L{ K k; };
struct sub_140467990{ char c[0x10]; L l; sub_140173530 m; ~sub_140467990(); };
sub_140467990::~sub_140467990(){ sub_140285650(this); }
