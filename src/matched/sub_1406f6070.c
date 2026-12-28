typedef struct E E;
typedef struct O O;
typedef struct { void (*f[32])(O*, void*, E*, int); } VT;
struct O { VT* vt; };
struct E { void* p0; O* obj; int off; char pad[0x1c]; unsigned int b0 : 6, b6 : 1, b7 : 3, b10 : 1; };
extern E* sub_140188d10(void*, int);
extern int dword_14146f1c8, dword_14146f1cc;
void sub_1406f6070(void* list, char* base, void* u, int arg)
{
    int i = 0;
    E* e = sub_140188d10(list, 0);
    while (e->p0) {
        char* p = base + e->off;
        dword_14146f1c8 += e->b6;
        dword_14146f1cc += e->b10;
        e->obj->vt->f[25](e->obj, p, e, arg);
        dword_14146f1c8 -= e->b6;
        dword_14146f1cc -= e->b10;
        e = sub_140188d10(list, ++i);
    }
}
