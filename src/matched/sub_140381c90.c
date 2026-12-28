struct IU { virtual long QI(const void*, void**); virtual unsigned long AddRef(); virtual unsigned long Release(); };
struct Surf : IU { };
struct Tex { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual long Get(unsigned, IU**); };
struct SC { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual long GetBB(int, int, IU**); };
struct Dev { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual long Stretch(IU*, const void*, IU*, const void*, int); };
void f(char* self, Tex* src)
{
    IU* a;
#define T (*(void**)(self + 0x4d8))
    if (*(int*)(self + 0x4e0)) {
        if (((SC*)T)->GetBB(0, 0, &a)) return;
    } else if ((__int64)T == 1) {
        a = *(IU**)(self + 0x4d0);
        a->AddRef();
    } else {
        if (((Tex*)T)->Get(0, &a)) return;
    }
    IU* b;
    if (src->Get(0, &b)) return;
    if ((*(Dev**)(self + 0x4c8))->Stretch(a, 0, b, 0, 0) >= 0) {
        if (a) a->Release();
        a = 0;
        if (b) b->Release();
    }
}
