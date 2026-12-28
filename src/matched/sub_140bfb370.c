typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
i64 _InterlockedExchange64(i64 volatile*,i64); void _mm_pause(void);
#pragma intrinsic(_InterlockedExchange64,_mm_pause)
void _ReadWriteBarrier(void);
typedef struct{u8 pad[0x48]; u64 f48; u8 pad2[0x30]; i64 volatile lock;}O;
typedef struct{O*o; u64*sz; u64*out;}C;
void sub_140bfb370(C*c){ i64 volatile*l=&c->o->lock; u64 a,v; if(_InterlockedExchange64(l,(i64)l)){ do{ do _mm_pause(); while(*l); }while(_InterlockedExchange64(l,(i64)l)); }
 v=c->o->f48; a=*c->sz; v-=(v<a?v:a); c->o->f48=v; *c->out=c->o->f48; { O*o=c->o; _ReadWriteBarrier(); o->lock=0; } }
