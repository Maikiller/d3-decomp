typedef struct O O;
typedef struct { char p[0x58]; long (*Lock)(O*, unsigned, unsigned, void**, unsigned); long (*Unlock)(O*); } VT;
struct O { VT* vt; };
typedef struct { void* a; void* b; unsigned ap; unsigned __int64 sz; unsigned st, prot, type; } MBI;
__declspec(dllimport) unsigned __int64 __stdcall VirtualQuery(const void*, MBI*, unsigned __int64);
typedef struct { unsigned flags; char p[0xc]; O* res; void* data; } B;
int sub_140387c30(void* t, B* b)
{
    O* r = b->res;
    MBI m;
    int ok;
    if (r->vt->Lock(r, 0, b->flags & 0x7fffffff, &b->data, 0x810) == 0) {
        VirtualQuery(b->data, &m, sizeof(m));
        ok = (m.prot & 0x600) == 0;
        if (r->vt->Unlock(r) == 0) {
            b->data = 0;
            return ok;
        }
    }
    return 0;
}
