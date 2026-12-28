typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
#define VF(o,off) ((*(void***)(o))[(off)/8])
typedef struct N { u32 id; u32 pad; u32 a : 3; u32 x : 1; u32 y : 1; } N;
typedef struct N2 { u32 id; u32 pad; } N2;
typedef struct It { u32 mask; u64 z; } It;
extern void *sub_1406fca40(void *, It *, N **);
extern void sub_1406fe700(void *, u32, int, int, int, int);
void f(char *o)
{
    if (F(void *, o, 0x20)) {
        It it;
        N *n;
        it.mask = 0x3ffff;
        it.z = 0;
        while (sub_1406fca40(o, &it, &n)) {
            N *p = n;
            if (F(volatile u32, p, 8) & 8) F(volatile u32, p, 8) &= ~8;
            if (F(volatile u32, p, 8) & 0x10) F(volatile u32, p, 8) &= ~0x10;
            sub_1406fe700(o, p->id, 0, 0, 0, 0);
        }
    }
}
