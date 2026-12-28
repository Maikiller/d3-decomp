typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
#define VF(o,off) ((*(void***)(o))[(off)/8])
extern float sub_140188d20(void *);
typedef struct T { volatile float a; int b, c, d; } T;
int f(void *a, int *out, void *s)
{
    T t = { sub_140188d20(s) * 60.0f };
    *out = (int)t.a;
    return 1;
}
