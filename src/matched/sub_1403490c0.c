// flags: /O2 /GS- /TP
extern "C" {
struct S; int* c1(); void c2(int,int,const char*,const char*); extern const char s1[],s2[]; void sub_1403490c0(){ c2(23,c1()[4],s1,s2); }
}
