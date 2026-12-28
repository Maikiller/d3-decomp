struct sub_140918ee0{ ~sub_140918ee0(); };
#pragma code_seg(".aux")
struct M{ sub_140918ee0 n; __forceinline ~M(){} };
#pragma code_seg()
struct sub_140918d70{ char p[0x8]; M m; ~sub_140918d70(); };
sub_140918d70::~sub_140918d70(){}
