typedef struct O O;
typedef struct { char p0[0x38]; long (*f38)(O*, void*, int, void*); char p1[8]; long (*f48)(O*, void*, int, void*); } VT;
typedef struct { char p0[0x48]; long (*f48)(O*, int, const void*, void*); } VT0;
struct O { void* vt; };
typedef struct { char p0[0x18]; void* h; char p1[0x10]; void* f30; void* f38; } D;
typedef struct { char p0[0x90]; O* a; O* b; char p1[0xd8 - 0xa0]; D* d; } T;
extern const char g_14104c668[];
int sub_14038ef80(T* t)
{
    if (((VT0*)t->a->vt)->f48(t->a, 0, g_14104c668, (char*)t->d + 0x18) < 0) return 0;
    if (((VT*)t->b->vt)->f48(t->b, t->d->h, 0, &t->d->f38) < 0) return 0;
    if (((VT*)t->b->vt)->f38(t->b, t->d->h, 0, &t->d->f30) < 0) return 0;
    return 1;
}
