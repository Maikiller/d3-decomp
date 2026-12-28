typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
#define VF(o,off) ((*(void***)(o))[(off)/8])
typedef struct E { void *p0; void *ty; int off; char pad[0x1c]; u32 fl; char rest[0x8c]; } E;
typedef struct O { char p[0x18]; E *arr; } O;
extern int sub_1406f9980(void *, void *);
extern E *sub_140188d10(void *, int);
extern int sub_140189850(E *);
extern u32 sub_140189c10(void *);
extern void sub_14017dbf0(void *, char *);
extern void sub_14017de10(void *, const char *, int);
extern const char *g_14120c108;
__declspec(dllimport) char *_itoa(int, char *, int);
void f(void *a, char *p, u16 *v, void *s)
{
    char buf[17];
    int x = *v;
    if (F(u32, F(char *, p, 0x20), 0x30) & 0x80000) {
        _itoa(x, buf, 2);
        sub_14017dbf0(s, buf);
    } else
        sub_14017de10(s, g_14120c108, x);
}
