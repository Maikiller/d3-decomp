// sub_140e01cb0
struct sub_140e02cb0{ ~sub_140e02cb0(); };
#pragma code_seg(".aux")
struct M{ sub_140e02cb0 n; __forceinline ~M(){} };
#pragma code_seg()
struct sub_140e01cb0{ char p[0x8]; M m; ~sub_140e01cb0(); };
sub_140e01cb0::~sub_140e01cb0(){}
