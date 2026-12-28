struct IU { virtual long QI(const void*, void**); virtual unsigned long AddRef(); virtual unsigned long Release(); };
typedef long (*F18)(void*, int, void**);
typedef long (*SR)(void*, unsigned, void*);
struct Slot { void* t; int flag; int pad; };
void f(char* self, unsigned i, void* tex)
{
    Slot* sl = (Slot*)(self + 0x4d8);
    if (sl[i].t == tex) return;
    IU* s;
    if (!tex) s = (IU*)tex;
    else if ((__int64)tex == 1) {
        s = *(IU**)(self + 0x4d0);
        s->AddRef();
    } else {
        if ((*(F18*)(*(char**)tex + 0x90))(tex, 0, (void**)&s) < 0) return;
    }
    sl[i].t = tex;
    sl[i].flag = 0;
    void* d = *(void**)(self + 0x4c8);
    if ((*(SR*)(*(char**)d + 0x128))(d, i, s) >= 0) {
        if (s) s->Release();
    }
}
