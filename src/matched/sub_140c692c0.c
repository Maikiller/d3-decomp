typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;
int sub_140c692c0(u8* b,u64 n,u32* pos){ u32 i; u8 c; do{ i=*pos; if(n < (u64)(u32)(i+1)) return 2; c=b[i]; if((c&0xc0)==0xc0){ i+=2; if(n<(u64)i) return 2; *pos=i; return 0; } if(c&0xc0) return 1; i=i+1+c; if(n<(u64)i) return 2; *pos=i; }while(c); return 0; }
