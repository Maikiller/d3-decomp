typedef struct O O;
typedef struct E E;
typedef struct { void* f[23]; void (*cp)(O*, void*, void*, void*, E*); } VT;
struct O { VT* vt; };
struct E { void* p0; O* obj; int off; };
extern E* sub_140188d10(void*, int);
void sub_1406f63c0(void* list, char* a, char* b, void* c)
{
    int i = 0;
    E* e = sub_140188d10(list, 0);
    while (e->p0) {
        e->obj->vt->cp(e->obj, a + e->off, b + e->off, c, e);
        e = sub_140188d10(list, ++i);
    }
}
