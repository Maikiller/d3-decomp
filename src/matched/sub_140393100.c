typedef unsigned __int64 u64;
typedef struct { char p[0x228]; char* s; char r[0x238 - 0x228 - 8]; } M;
u64 sub_140113ee0(void*);
u64 sub_140392d00(void*, int, void*, void*, int, u64, u64, void*);
u64 sub_140393100(void* a, void* b, int c, void* d, char* obj, int idx)
{
    char* s = (*(M**)(obj + 0x20))[idx].s;
    u64 r = sub_140113ee0(obj);
    u64 q;
    q = sub_140392d00(b, c, d, obj, idx, 0, r, s + 0x120);
    *(int*)(s + 0x698) = *(int*)(s + 0x128);
    return q;
}
