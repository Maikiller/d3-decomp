typedef unsigned int u32;
typedef unsigned __int64 u64;
extern "C" void *sub_140175460(u64);
struct Input;
extern "C" u32 sub_140af7c00(Input *);
extern "C" bool sub_140b04c80(Input *, u32, void *);
extern "C" bool sub_140783800(Input *, void *);
extern "C" bool sub_140af7e90(Input *, u64 *);
struct Pair { u32 first; bool second; };
struct Input {
    void *data;
    unsigned char *cur, *end;
    int limit, flags;
    u32 tag;
    unsigned char done;
    int stop, overflow;
    __forceinline void Advance(int n) { cur += n; }
    __forceinline bool ReadVarint64(u64 *value) {
        if (cur < end && *cur < 0x80) {
            *value = *cur;
            Advance(1);
            return true;
        }
        return sub_140af7e90(this, value);
    }
    __forceinline Pair ReadTagWithCutoff(u32 cutoff) {
        if (cur < end && (signed char)cur[0] > 0) {
            tag = cur[0];
            Advance(1);
            Pair p = { tag, cutoff >= 0x7f || tag <= cutoff };
            return p;
        }
        tag = sub_140af7c00(this);
        Pair p = { tag, tag - 1 < cutoff };
        return p;
    }
};
struct sub_140934b60 {
    u64 fields[5];
    void *operator new(u64) { return sub_140175460(0x28); }
    void operator delete(void *);
    sub_140934b60();
};
extern "C" bool sub_14098c0d0(char *p, Input *in) {
    u32 tag;
    for (;;) {
        Pair pr = in->ReadTagWithCutoff(0x7f);
        tag = pr.first;
        if (!pr.second) goto unknown;
        switch ((int)(tag >> 3)) {
        case 1:
            if (tag != 0xa) goto unknown;
            *(u32 *)(p + 0x10) |= 1;
            if (!*(void **)(p + 0x18)) *(void **)(p + 0x18) = new sub_140934b60;
            if (!sub_140783800(in, *(void **)(p + 0x18))) return false;
            if (in->cur < in->end && *in->cur == 0x10) { ++in->cur; goto second; }
            break;
        case 2:
            if (tag != 0x10) goto unknown;
        second:
            { u64 v; if (!in->ReadVarint64(&v)) return false; *(bool *)(p + 0x20) = v != 0; }
            *(u32 *)(p + 0x10) |= 2;
            if (in->cur == in->end && (in->overflow || in->limit == in->stop)) {
                in->tag = 0;
                in->done = 1;
                return true;
            }
            break;
        default:
        unknown:
            if (!tag || (tag & 7) == 4) return true;
            if (!sub_140b04c80(in, tag, p + 0x8)) return false;
            break;
        }
    }
}
