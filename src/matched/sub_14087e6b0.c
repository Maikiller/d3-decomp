typedef unsigned __int64 u64; typedef unsigned int u32; typedef unsigned char u8;
typedef struct { char p[0x10]; int k; int q; } E;
int sub_14087e6b0(char*a,int k){ if(k!=-1){ int i,n; if(k==-3) return 1; n=*(int*)(a+0x14);
 for(i=0;i<n;i++) if((*(E**)(a+0x60))[i].k==k) return 1; } return 0; }
