// sub_140e01960
struct sub_140e02d20{ ~sub_140e02d20(); };
#pragma code_seg(".aux")
struct M{ sub_140e02d20 n; __forceinline ~M(){} };
#pragma code_seg()
struct sub_140e01960{ char p[0x8]; M m; ~sub_140e01960(); };
sub_140e01960::~sub_140e01960(){}
