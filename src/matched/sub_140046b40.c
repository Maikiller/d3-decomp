// inicializador dinamico (??__E) do global em 0x141672760: ctor inline chama 0x14087fa00(this); atexit(??__F)
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o ??__E
void sub_14087fa00(void *);
struct B_x140046b40 { ~B_x140046b40(); };
struct S_x140046b40 : B_x140046b40 { S_x140046b40() { sub_14087fa00(this); } ~S_x140046b40(); };
S_x140046b40 g_obj_x140046b40;
