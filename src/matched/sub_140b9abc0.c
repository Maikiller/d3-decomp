typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
u8 sub_140b9abc0(char** c, char* e, char** out){ int depth; char* p; *out=*c; depth=0; for(p=*c;p<e;){ char ch=*p; if(ch=='{') depth++; else if(ch=='}'){ if(--depth<=0){ if(!depth) *c=p+1; return 1; } } else if(ch==','){ if(!depth) return 1; } p++; *c=p; } return depth==0; }
