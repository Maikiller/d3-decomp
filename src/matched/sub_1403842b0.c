typedef struct O O;
typedef struct { char p0[0x10]; unsigned long (*Release)(O*); char p1[0x90 - 0x18]; long (*GetSurf)(O*, unsigned, O**); char p2[0x138 - 0x98]; long (*SetDS)(O*, O*); } VT;
struct O { VT* vt; };
typedef struct { char p0[0x4c8]; O* dev; char p1[0x30]; O* cur; } T;
void sub_1403842b0(T* t, O* tex, int isSurf)
{
    O* s;
    if (t->cur == tex) return;
    s = 0;
    t->cur = tex;
    if (tex) {
        if (!isSurf) {
            if (tex->vt->GetSurf(tex, 0, &s)) return;
        } else
            s = tex;
    }
    if (t->dev->vt->SetDS(t->dev, s) >= 0 && !isSurf && s)
        s->vt->Release(s);
}
