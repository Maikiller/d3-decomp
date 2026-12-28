// flags: /O2 /GS- /TP
extern "C" {
struct S{ long long a,b,c; }; void c1(S*,int); S* sub_140bb9210(S* s,long long a,int n){ s->a=a; s->b=0; s->c=0; c1(s,n); return s; }
}
