void F(int,const char*,int,int); __declspec(noreturn) void G(int);
extern const char S[];
int f(int x){ int r; switch(x){ case 0: r=0; break; case 1: r=1; break; case 2: r=2; break; default: r=1; F(0,S,0x91e,r); G(r); } return r; }
