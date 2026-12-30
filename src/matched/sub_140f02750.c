struct sub_1402ae450 { char data[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 {
    sub_140ad10f0(int, const char *, int);
    sub_140ad10f0 &sub_140ad1360(const char *);
};
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
extern "C" char g_141214700[], g_14108b940[];
extern "C" void sub_140af7270(void *, const void *);
typedef unsigned __int64 u64;
extern "C" void *sub_140175460(u64);
struct Allocated {
    void *operator new(u64 size) { return sub_140175460(size); }
    void operator delete(void *);
};
inline bool hasbit(const unsigned &mask, unsigned bit) { return (mask & (1u << bit)) != 0; }
struct sub_140934c10 : Allocated {
    char data[0x38];
    sub_140934c10();
    void sub_14093d8d0(const sub_140934c10 &);
};
struct sub_140934ab0 : Allocated {
    char data[0x28];
    sub_140934ab0();
    void sub_14093d310(const sub_140934ab0 &);
};
struct Message {
    void *vtable;
    char unknown[8];
    unsigned mask, cached;
    sub_140934c10 *first;
    u64 number;
    sub_140934ab0 *second;
    bool flag;
};
extern "C" Message *g_141872270;
extern "C" void sub_140f02750(Message *self, const Message &from) {
    !(&from == self) ? (void)0 : LogFinisher().sub_140ad1230(
        sub_140ad10f0(3, g_141214700, 0x1ff5).sub_140ad1360(g_14108b940));
    if (from.mask & 0xff) {
        if (from.mask & 1) {
            self->mask |= 1;
            if (!self->first) self->first = new sub_140934c10;
            self->first->sub_14093d8d0(*(from.first ? from.first : g_141872270->first));
        }
        if (hasbit(from.mask, 1)) {
            const u64 value = from.number;
            self->mask |= 2;
            self->number = value;
        }
        if (hasbit(from.mask, 2)) {
            self->mask |= 4;
            if (!self->second) self->second = new sub_140934ab0;
            self->second->sub_14093d310(*(from.second ? from.second : g_141872270->second));
        }
        if (hasbit(from.mask, 3)) {
            const bool value = from.flag;
            self->mask |= 8;
            self->flag = value;
        }
    }
    sub_140af7270((char *)self + 0x8, (char *)&from + 0x8);
}
