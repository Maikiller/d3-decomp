typedef struct V3 { int x, y, z; } V3;
typedef struct R { int v; char has; } R;
typedef struct O { int v; int has; } O;
static __forceinline void setv(O* o, int v) { o->v = v; o->has = 1; }
char* sub_14017dce0(void* p);
int sub_140344fc0(void* a, void* b);
int sub_1404a0290(void* p);
void sub_1406be280(void* a, void* b);
typedef void (*f5)(void*, R*, void*);
void sub_1406bb5e0(char* o, V3* in, char* out)
{
    ((V3*)out)->x = in->x;
    ((V3*)out)->y = in->y;
    ((V3*)out)->z = in->z;
    if (*(void**)(sub_14017dce0(o) + 0x130) && sub_140344fc0(*(void**)(sub_14017dce0(o) + 0x130), out)) {
        setv((O*)(out + 0x2c4), sub_1404a0290(*(void**)(o + 8)));
    } else {
        R r;
        (*(f5**)o)[5](o, &r, out);
        if (r.has) {
            setv((O*)(out + 0x2c4), r.v);
        }
    }
    sub_1406be280(out, out);
}
