// sub_1405283f0
struct sub_1401ff7f0{ ~sub_1401ff7f0(); };
#pragma code_seg(".aux")
struct M{ sub_1401ff7f0 n; __forceinline ~M(){} };
#pragma code_seg()
struct sub_1405283f0{ char p[0x10]; M m; ~sub_1405283f0(); };
sub_1405283f0::~sub_1405283f0(){}
