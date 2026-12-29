struct sub_1402ae450{ char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450{ sub_140ad10f0(int, const char*, int); sub_140ad10f0& sub_140ad1360(const char*); };
typedef sub_140ad10f0 LogMessage;
struct LogFinisher{ void sub_140ad1230(sub_140ad10f0&); };
struct Unk { void sub_140af7270(const Unk &); void *p; };
typedef unsigned __int64 u64;
extern "C" void *sub_140175460(u64);
struct Sub {
    char d[0x28];
    void sub_14092f7d0(const Sub &);
    void *operator new(u64 n) { return sub_140175460(n); }
    void operator delete(void *, u64);
};
struct sub_14092f390 : Sub { sub_14092f390(); };
struct M {
    void *vt;
    Unk unk;
    unsigned has[2];
    Sub *sub;
    int val;
    bool has_a() const { return (has[0] & 0x1u) != 0; }
    bool has_b() const { return (has[0] & 0x2u) != 0; }
};
extern "C" M *g_1418726c0;
extern "C" void sub_140f1a0a0(M *self, const M &from)
{
    !(&from == self) ? (void)0 : LogFinisher().sub_140ad1230(LogMessage(0x3, "D:\\BuildServer-Dev\\1\\work\\code\\branches\\2_8_0\\build\\package_cache\\bgs-sdk\\6.5.1\\src\\low\\pb\\client\\channel_invitation_service.pb.cc", 0xa1d).sub_140ad1360("CHECK failed: (&from) != (this): "));
    if (from.has[0] & 0xffu) {
        if (from.has_a()) {
            self->has[0] |= 0x1;
            if (!self->sub)
                self->sub = new sub_14092f390;
            self->sub->sub_14092f7d0(from.sub ? *from.sub : *g_1418726c0->sub);
        }
        if (from.has_b()) {
            int v = from.val;
            self->has[0] |= 0x2;
            self->val = v;
        }
    }
    self->unk.sub_140af7270(from.unk);
}
