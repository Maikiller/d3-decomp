// dynamic initializer (??__E) of the global at 0x1416726a0: inline ctor calls 0x14087fa00(this); atexit(??__F)
// flags: /O2 /TP /GS- /EHsc ; the matched function is the ??__E
void sub_14087fa00(void *);
struct B_x140046ac0 { ~B_x140046ac0(); };
struct S_x140046ac0 : B_x140046ac0 { S_x140046ac0() { sub_14087fa00(this); } ~S_x140046ac0(); };
S_x140046ac0 g_obj_x140046ac0;
