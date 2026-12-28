typedef unsigned char u8; typedef unsigned long long u64;
typedef struct V16 { u64 a, b; } V16;
typedef struct Vec { V16* b; V16* e; V16* c; } Vec;
void sub_140146350(void*, void*);
u8 sub_14014ccf0(void*);
u64 sub_140115e50(void*);
u8 sub_140152be0(void*);
int sub_14014e5d0(void*, u64, void*);
V16* sub_1401464f0(void*, u64, int);
void sub_140141bf0(void*, V16*, V16*);
void sub_140147820(void*);
struct C { char x[0x50]; C(void*); ~C(); };
void sub_140148370(char* o)
{
    V16 tmp;
    C it(*(void**)(o + 0x340));
    while (!sub_14014ccf0(&it)) {
        u64 k = sub_140115e50(&it);
        if (!sub_140152be0(&it)) {
            int r = sub_14014e5d0(*(void**)(o + 0x290), k, *(void**)(o + 0x288));
            V16* v = sub_1401464f0(&tmp, k, r);
            Vec* vec = (Vec*)(o + 0x348);
            if (vec->e != vec->c) { *vec->e = *v; vec->e++; }
            else sub_140141bf0(vec, vec->e, v);
        }
    }
    o[0x360] = 1;
}
