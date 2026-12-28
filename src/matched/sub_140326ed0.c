typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct{u64 v; int type;} A;
int sub_140326ed0(char *p){ A *a; if(*(u64*)(p+0x10) && (a=*(A**)(p+8))!=0 && a->type==2){ u64 v=a->v; if(v>=0xe09c) return 6; if(v>=0x80e8) return 5; if(v>=0x2904) return 4; if(v>=0x1770) return 3; if(v>=0xbb8) return 2; return v>=0x3e8; } return 0; }
