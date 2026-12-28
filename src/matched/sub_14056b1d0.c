// flags: /O2 /TP /GS- /EHa
extern "C" void d(void*);
struct I{ void* p; void* q; long long cap; char x[16]; bool own; ~I(){ if(own && cap>=0) d(p); } };
struct sub_14056b1d0{ I m; ~sub_14056b1d0(); }; sub_14056b1d0::~sub_14056b1d0(){}
