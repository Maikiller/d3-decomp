// flags: /O2 /TP /GS- /EHa
extern "C" void d(void*);
struct M{ void* p; ~M(){ d(p); } }; struct sub_140147a60{ M a; M b; ~sub_140147a60(); }; sub_140147a60::~sub_140147a60(){}
