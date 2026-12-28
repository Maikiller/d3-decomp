typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
#define VF(o,off) ((*(void***)(o))[(off)/8])
typedef struct E { void *p0; void *ty; int off; char pad[0x1c]; u32 fl; char rest[0x8c]; } E;
typedef struct O { char p[0x18]; E *arr; } O;
extern int sub_1406f9980(void *, void *);
extern E *sub_140188d10(void *, int);
extern int sub_140189850(E *);
extern u32 sub_140189c10(void *);
extern char *sub_14017dce0(void *);
extern char *sub_140189840(void *, void *);
__declspec(dllimport) int strtol(const char *, char **, int);
__declspec(dllimport) int atoi(const char *);
struct V { virtual void a(); virtual void b(); virtual int size(); };
int f(void *a, char *p, void *s, int *out)
{
    char *x = F(char *, p, 0x20);
    u32 fl = F(u32, x, 0x30);
    if (!(fl & 0x10000)) {
        if (fl & 0x80000) { *out = strtol(sub_14017dce0(s), 0, 2); return 1; }
        *out = atoi(sub_14017dce0(s));
        return 1;
    } else {
        int v = F(int, sub_140189840(x, out), 4);
        V *t = *(V **)(x + 0x38);
        int r = t->size();
        *out = v / r;
        return 1;
    }
}
