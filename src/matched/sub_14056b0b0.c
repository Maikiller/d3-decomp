void sub_140175be0(void*);
struct S{ void* p; void* n; __int64 cap; void* x[2]; ~S(){ if(cap>=0) sub_140175be0(p); } };
struct Q{ S a; S b; };
struct O{ char d[0x50]; bool has; ~O(){ if(has) ((Q*)d)->~Q(); } };
struct sub_14056b0b0{ O o; ~sub_14056b0b0(); };
sub_14056b0b0::~sub_14056b0b0(){}
