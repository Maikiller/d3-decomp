typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;typedef long long s64;
int sub_140eae620(u8*o,float*v){ float r=v[3]; s64 i=6; float*p=(float*)(o+0x68); do{ p-=4; i--; if(p[-2]*v[0]+p[-1]*v[1]+(p[0]*v[2]+p[1])>r) return 0; }while(i); return 1; }
