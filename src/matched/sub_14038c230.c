typedef struct O O;
typedef struct { void* q; void* a; unsigned long (*Release)(O*); char p[0x38 - 0x18]; long (*Get)(O*, int, O**); void (*Desc)(O*, void*); } VT;
struct O { VT* vt; };
void sub_140175490(void*, int);
typedef struct { char p[0x100]; int w, h; char r[0x28]; } D;
void sub_14038c230(char* t, int* w, int* h)
{
    O* s = 0;
    O* d = *(O**)(t + 0x88);
    D desc;
    d->vt->Get(d, 0, &s);
    sub_140175490(&desc, sizeof(desc));
    s->vt->Desc(s, &desc);
    *h = desc.h;
    *w = desc.w;
    s->vt->Release(s);
}
