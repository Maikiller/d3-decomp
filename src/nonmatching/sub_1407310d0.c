typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
#define VF(o,off) ((*(void***)(o))[(off)/8])
extern char *sub_14017dce0(void *);
__declspec(dllimport) double atof(const char *);
typedef struct T { volatile float a; int b, c, d; } T;
void f(void *a, void *b, int *out, void *s)
{
    T t = { (float)atof(sub_14017dce0(s)) * 60.0f };
    *out = (int)t.a;
}
