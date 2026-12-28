// flags: /O2 /GS- /TP
extern "C" {
struct S; int* c1(); void c2(int,int,const char*,const char*); extern const char s1[],s2[]; void sub_140349020(){ c2(25,c1()[5],s1,s2); }
}
