struct sub_1402ae450{ char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450{ sub_140ad10f0(int, const char*, int); sub_140ad10f0& sub_140ad1360(const char*); };
typedef sub_140ad10f0 LogMessage;
struct LogFinisher{ void sub_140ad1230(sub_140ad10f0&); };
struct Unk { void sub_140af7270(const Unk &); void *p; };
typedef unsigned __int64 u64;
extern "C" const char g_1411307b0[];
struct M {
    void *vt;
    Unk unk;
    unsigned has[2];
    u64 b;
    u64 c;
    int a;
    bool has_a() const { return (has[0] & 0x1u) != 0; }
    bool has_b() const { return (has[0] & 0x2u) != 0; }
    bool has_c() const { return (has[0] & 0x4u) != 0; }
};
extern "C" void sub_140974db0(M *self, const M &from)
{
    !(&from == self) ? (void)0 : LogFinisher().sub_140ad1230(LogMessage(0x3, g_1411307b0, 0x10d2).sub_140ad1360("CHECK failed: (&from) != (this): "));
    if (from.has[0] & 0xffu) {
        if (from.has_a()) {
            int v = from.a;
            self->has[0] |= 0x1;
            self->a = v;
        }
        if (from.has_b()) {
            u64 v = from.b;
            self->has[0] |= 0x2;
            self->b = v;
        }
        if (from.has_c()) {
            u64 v = from.c;
            self->has[0] |= 0x4;
            self->c = v;
        }
    }
    self->unk.sub_140af7270(from.unk);
}
