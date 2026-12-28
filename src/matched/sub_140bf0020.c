// sub_140bf0020
struct sub_140b77ff0{ ~sub_140b77ff0(); };
#pragma code_seg(".aux")
struct M{ sub_140b77ff0 n; __forceinline ~M(){} };
#pragma code_seg()
struct sub_140bf0020{ char p[0x18]; M m; ~sub_140bf0020(); };
sub_140bf0020::~sub_140bf0020(){}
