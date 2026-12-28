struct VP { float x, y, w, h, mn, mx; };
struct Ctx { virtual void a(); };
struct R { int l, t, r, b; };
typedef void (*SV)(void*, unsigned, VP*);
typedef int (*GI)(void*);
void f(char* self, R* rc)
{
    int idx = (*(GI*)(*(char**)self + 0x330))(self);
    int l = rc->l, t = rc->t;
    VP vp[1] = { { (float)l, (float)t, (float)(rc->r - l), (float)(rc->b - t), 0.0f, 1.0f } };
    void* c = *(void**)(self + (__int64)idx * 0x30a0 + 0x908);
    (*(SV*)(*(char**)c + 0x160))(c, 1, vp);
}
