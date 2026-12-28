// flags: /O2 /GS- /TP
extern "C" {
void** c1(); void c2(void*,const char*); extern const char s1[]; extern int g; void sub_1402e0070(){ c2(*c1(),s1); g=0; }
}
