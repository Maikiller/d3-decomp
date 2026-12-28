typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;typedef long long s64;
typedef struct{u8 pad[0x38]; char*p; u8 pad2[8]; int n;}S; int sub_140e62ba0(S*s,int a,int b){ int i=0; int n=s->n; if(n>0){ char*e=s->p; do{ if((u8)e[1]==a && (u8)e[(s64)e[0]*4+1]==b) return i&0xfffe; i++; e+=4; }while(i<n);} return -1; }
