typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
typedef struct{u32 lo; u32 m:20; u32 e:11; u32 s:1;} W; union U{double d; W w;};
int sub_140c235e0(double d){ union U x; x.d=d;
 if(!x.w.e){ if(!x.w.m) return x.w.lo?-2:0; return -2; }
 if(x.w.e==0x7ff){ if(!x.w.m && !x.w.lo) return 1;
  if(x.w.m&0x80000){ if(x.w.s && !x.w.lo) return x.w.m==0x80000?4:2; return 2; } return 3; }
 return -1; }
