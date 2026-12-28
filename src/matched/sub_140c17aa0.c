typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
typedef struct{int a,b; u8 c; u8 p9[7]; int d; u8 e; u8 p15[35]; s8 f;} S;
char sub_140c17aa0(int k,S *s,void *u,char *o){
 switch(k){
 default: return 1;
 case 0: if(s->f!=-1) goto bad; if(s->e!=0) goto bad;
 case 1: case 2: if(s->a!=-1) goto bad;
 case 3: if(s->b!=-1) goto bad;
 case 4: if(s->d!=0) goto bad; if(s->c!=0) goto bad; return 1;
 }
bad: *o=1; return 0; }
