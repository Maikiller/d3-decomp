typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
#define VF(o,off) ((*(void***)(o))[(off)/8])
typedef struct I { void *p; char r[0x18]; int v; int pad; } I;
typedef struct O { char a[0xc]; u32 n; I *items; char b[4]; u32 bytes; } O;
extern void sub_140113190(void *, O *);
extern int sub_140189a90(void *);
extern void sub_1407018e0(O *);
void f(void *x, O *o)
{
    u32 i;
    sub_140113190(x, o);
    if (o->bytes) {
        o->n = o->bytes / 40;
        for (i = 0; i != o->n; i++) {
            I *it = &o->items[i];
            it->v = sub_140189a90(it->p);
        }
    } else
        o->n = 0;
    sub_1407018e0(o);
}
