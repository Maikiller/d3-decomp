int F(void); int G(void);
extern unsigned g1;
#pragma code_seg(".x")
__forceinline int h(unsigned v){ switch(v){case 1: case 5: case 8: return 1;} return 0; }
#pragma code_seg()
int f(){ if(F()==0xbb8){ if(G()==1) return 1; unsigned v=g1; if(v==1||v==5||v==8) return 1; return 0; } return 0; }
