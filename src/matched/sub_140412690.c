typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define P(o,t) (*(t*)((char*)p+(o)))
struct W{float x,y; __forceinline void set(float a,float b){x=a;y=b;}};
extern "C" void sub_140412690(W*o,W*s,void*u,W*a){s->set(32.0f,a->y); o->set(0,0); o->x=a->x-s->x;}
