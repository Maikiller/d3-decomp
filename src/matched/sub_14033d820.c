// flags: /O2 /GS- /TP
extern "C" {
char* c1(); int c2(); void c3(void*,int); void sub_14033d820(){ void* q=*(void**)(*(char**)(c1()+0x20)+0x20); c3(q,c2()); }
}
