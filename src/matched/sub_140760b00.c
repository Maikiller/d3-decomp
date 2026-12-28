struct N{int id; char p[0x1c]; N*next;};
static __forceinline bool has(const int*s,int v){ for(int i=0;i<24;i++) if(v==s[i]) return true; return false;}
int g(N*n,const int*a,const int*b,int use){ for(;n;n=n->next){ if(a && has(a,n->id)) return 1; if(b && use && has(b,n->id)) return 1;} return 0;}
