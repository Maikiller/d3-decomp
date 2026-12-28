struct sub_140b77ff0{ ~sub_140b77ff0(); };
#pragma code_seg(".aux")
struct M{ sub_140b77ff0 n; __forceinline ~M(){} };
#pragma code_seg()
struct sub_140b78430{ char p[0x10]; M m; ~sub_140b78430(); };
sub_140b78430::~sub_140b78430(){}
