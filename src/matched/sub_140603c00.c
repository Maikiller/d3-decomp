// sub_140603c00
struct sub_140930960{ ~sub_140930960(); };
#pragma code_seg(".aux")
struct M{ sub_140930960 n; __forceinline ~M(){} };
#pragma code_seg()
struct sub_140603c00{ char p[0x8]; M m; ~sub_140603c00(); };
sub_140603c00::~sub_140603c00(){}
