typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
float sub_1405ac9e0(void*s,float c,float t,float st){if(!(t>=c)){c-=st; return c>t?c:t;} c+=st; return c<t?c:t;}
