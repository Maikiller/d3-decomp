struct sub_1402ae450 { char data[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 {
    sub_140ad10f0(int, const char *, int);
    sub_140ad10f0 &sub_140ad1360(const char *);
};
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
extern "C" char g_141135b30[], g_14108b940[];
extern "C" void sub_140af7270(void *, const void *);
typedef unsigned __int64 u64;
extern "C" void *sub_140175460(u64);
struct Allocated {
    void *operator new(u64 size) { return sub_140175460(size); }
    void operator delete(void *);
};
inline bool hasbit(const unsigned &mask, unsigned bit) { return (mask & (1u << bit)) != 0; }
struct sub_14092f390 : Allocated {
    char data[0x28];
    sub_14092f390();
    void sub_14092f7d0(const sub_14092f390 &);
};
struct sub_14099d640 : Allocated {
    char data[0x20];
    sub_14099d640();
    void sub_14099f2b0(const sub_14099d640 &);
};
struct Message {
    void *vtable;
    char unknown[8];
    unsigned mask, cached;
    sub_14092f390 *first;
    u64 number;
    sub_14099d640 *second;
};
extern "C" Message *g_141809150;
extern "C" void sub_140994f70(Message *self, const Message &from) {
    !(&from == self) ? (void)0 : LogFinisher().sub_140ad1230(
        sub_140ad10f0(3, g_141135b30, 0x834).sub_140ad1360(g_14108b940));
    if (from.mask & 0xff) {
        if (from.mask & 1) {
            self->mask |= 1;
            if (!self->first) self->first = new sub_14092f390;
            self->first->sub_14092f7d0(*(from.first ? from.first : g_141809150->first));
        }
        if (hasbit(from.mask, 1)) {
            const u64 value = from.number;
            self->mask |= 2;
            self->number = value;
        }
        if (hasbit(from.mask, 2)) {
            self->mask |= 4;
            if (!self->second) self->second = new sub_14099d640;
            self->second->sub_14099f2b0(*(from.second ? from.second : g_141809150->second));
        }
    }
    sub_140af7270((char *)self + 0x8, (char *)&from + 0x8);
}
