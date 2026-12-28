struct T { char d[0x10]; ~T(); };
struct S { T sub_140134ef0(void *); };
extern "C" S *sub_1401343f0();
T sub_140134ea0(void *a) { return sub_1401343f0()->sub_140134ef0(a); }
