typedef unsigned char u8; typedef unsigned int u32;
bool sub_140af7d80(void *in, u32 *v);
u32 sub_140af7c00(void *in);
int sub_140af7790(void *in, int len);
void sub_140af76c0(void *in, int lim);
void *sub_140782bb0(void *field);
bool sub_14084bfd0(void *m, void *in);
bool sub_140b04c80(void *in, u32 tag, void *unknown);
#include <utility>
typedef std::pair<u32, bool> Pair;
inline bool rv(char *in, u32 *v) { u8 *p = *(u8 **)(in + 0x8); if (p < *(u8 **)(in + 0x10) && *p < 0x80) { *v = *p; *(u8 **)(in + 0x8) = p + 1; return true; } return sub_140af7d80(in, v); }
inline bool inc(char *in) { return ++*(int *)(in + 0x38) <= *(int *)(in + 0x3c); }
inline void dec(char *in) { if (*(int *)(in + 0x38) > 0) --*(int *)(in + 0x38); }
inline bool readmsg(char *in, void *m) { u32 len; if (!rv(in, &len)) return false; if (!inc(in)) return false; int lim = sub_140af7790(in, len); if (!sub_14084bfd0(m, in)) return false; if (!*(bool *)(in + 0x24)) return false; sub_140af76c0(in, lim); dec(in); return true; }
struct In { char p0[8]; u8 *cur; u8 *end; int total; char p1[4]; u32 last; bool legit; char p2[3]; int limit; int after; };
inline bool expect(In *in, u32 t) { if (in->cur < in->end && in->cur[0] == t) { ++in->cur; return true; } return false; }
inline bool atend(In *in) { if (in->cur == in->end && (in->after != 0 || in->total == in->limit)) { in->last = 0; in->legit = true; return true; } return false; }
inline Pair rtag(char *in, u32 cutoff) {
    if (*(u8 **)(in + 0x8) < *(u8 **)(in + 0x10)) {
        if ((signed char)(*(u8 **)(in + 0x8))[0] > 0) {
            u32 tag = *(u32 *)(in + 0x20) = (*(u8 **)(in + 0x8))[0];
            ++*(u8 **)(in + 0x8);
            return std::make_pair(tag, cutoff >= 0x7f || tag <= cutoff);
        }
    }
    *(u32 *)(in + 0x20) = sub_140af7c00(in);
    return std::make_pair(*(u32 *)(in + 0x20), (u32)(*(u32 *)(in + 0x20) - 1) < cutoff);
}
inline int field(u32 t) { return (int)(t >> 3); }
bool sub_14084c1b0(char *self, char *in)
{
    for (;;) {
        Pair p = rtag(in, 0x7f);
        u32 tag = p.first;
        if (!p.second) goto unusual;
        switch (field(tag)) {
        case 3:
            if (tag == 0x1a) {
            parse:
                if (!readmsg(in, sub_140782bb0(self + 0x18))) return false;
            } else goto unusual;
            if (expect((In *)in, 0x1a)) goto parse;
            if (atend((In *)in)) return true;
            break;
        default:
        unusual:
            if (tag == 0 || (tag & 7) == 4) return true;
            if (!sub_140b04c80(in, tag, self + 0x8)) return false;
            break;
        }
    }
}
