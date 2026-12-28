// flags: /O2 /GS- /TP
extern "C" {
void* c1(); void sub_140acd430(char* p){ *(void**)(p+0x90)=c1(); *(void**)(p+0xa0)=c1(); }
}
