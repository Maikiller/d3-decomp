// inicializador dinamico (??__E) do global em 0x1416726a0: ctor inline chama 0x14087fa00(this); atexit(??__F)
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o ??__E
void sub_14087fa00(void *);
struct B_x140046ac0 { ~B_x140046ac0(); };
struct S_x140046ac0 : B_x140046ac0 { S_x140046ac0() { sub_14087fa00(this); } ~S_x140046ac0(); };
S_x140046ac0 g_obj_x140046ac0;
