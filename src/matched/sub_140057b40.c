// inicializador dinamico (??__E) do global em 0x1416f02a8: ctor inline chama 0x14017db00(this); atexit(??__F)
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o ??__E
void sub_14017db00(void *);
struct B_x140057b40 { ~B_x140057b40(); };
struct S_x140057b40 : B_x140057b40 { S_x140057b40() { sub_14017db00(this); } ~S_x140057b40(); };
S_x140057b40 g_obj_x140057b40;
