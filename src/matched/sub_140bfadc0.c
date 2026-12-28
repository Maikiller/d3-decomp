typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
int sub_140bfadc0(int* pa, int* pb){ int a=*pa, b;
 if(a==9 || (b=*pb)==9) return 9; if(a==8||b==8) return 8; if(a==7||b==7) return 7; if(a==14||b==14) return 14; if(a==20||b==20) return 20; if(a==15||b==15) return 15; return b; }
