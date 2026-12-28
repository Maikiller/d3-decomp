struct T { char d[0x10]; ~T(); };
struct S { T sub_140134720(void *); };
extern "C" S *sub_1401343f0();
T sub_1401346d0(void *a) { return sub_1401343f0()->sub_140134720(a); }
