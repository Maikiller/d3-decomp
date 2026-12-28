extern "C" void g(void*); struct M{ ~M(); char p[8]; };
struct W{ M m; ~W(){} };
struct sub_140a92160{ char z[8]; W a; ~sub_140a92160(); }; sub_140a92160::~sub_140a92160(){ g(this); }
