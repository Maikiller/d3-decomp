// flags: /O2 /GS- /TP
extern "C" {
struct S; int* c1(); void c2(int,int,const char*,const char*); extern const char s1[],s2[]; void sub_140349050(){ c2(22,c1()[3],s1,s2); }
}
