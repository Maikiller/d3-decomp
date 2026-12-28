typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
char sub_140c20c20(int e,int *o){ if(e==0){ *o=e; return 1; }
 { char r=1; switch(e){ case 0x2726: case 0x273c: case 0x273f: *o=4; break; case 0x277d: *o=3; break;
 default: r=0; break; case 8: case 0x2afb: *o=5; break; case 0x2afa: *o=1; break; case 0x2af9: *o=2; break; } return r; } }
