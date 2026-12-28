// dynamic initializer (??__E) of the global at 0x141672760: inline ctor calls 0x14087fa00(this); atexit(??__F)
// flags: /O2 /TP /GS- /EHsc ; the matched function is the ??__E
void sub_14087fa00(void *);
struct B_x140046b40 { ~B_x140046b40(); };
struct S_x140046b40 : B_x140046b40 { S_x140046b40() { sub_14087fa00(this); } ~S_x140046b40(); };
S_x140046b40 g_obj_x140046b40;
