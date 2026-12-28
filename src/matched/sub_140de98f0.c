struct sub_140de9a30{ ~sub_140de9a30(); };
#pragma code_seg(".aux")
struct M{ sub_140de9a30 n; __forceinline ~M(){} };
#pragma code_seg()
struct sub_140de98f0{ char p[0x8]; M m; ~sub_140de98f0(); };
sub_140de98f0::~sub_140de98f0(){}
