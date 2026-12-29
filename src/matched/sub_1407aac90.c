struct sub_1402ae450 { char data[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 {
    sub_140ad10f0(int, const char *, int);
    sub_140ad10f0 &sub_140ad1360(const char *);
};
struct Finish { void sub_140ad1230(sub_140ad10f0 &); };
extern char g_1410b49a0[];
extern "C" void *sub_140175460(unsigned __int64);
extern "C" void sub_140af7270(void *, const void *);
struct sub_1407481c0 {
    char data[0x30];
    sub_1407481c0();
    void sub_14074bcf0(const sub_1407481c0 &);
    void *operator new(unsigned __int64 n) { return sub_140175460(n); }
    void operator delete(void *);
};
struct Message {
    void *table;
    void *unknown;
    unsigned mask;
    sub_1407481c0 *child;
    int value;
    bool has(int bit) const { return (mask >> bit) & 1; }
};
extern Message *g_14178f4f0;
void sub_1407aac90(Message *self, const Message *from) {
    !(from != self) ? Finish().sub_140ad1230(sub_140ad10f0(3, g_1410b49a0, 0x1b58)
        .sub_140ad1360("CHECK failed: (&from) != (this): ")) : (void)0;
    if (from->mask & 0xff) {
        if (from->has(0)) {
            int value = from->value;
            self->mask |= 1;
            self->value = value;
        }
        if (from->has(1)) {
            self->mask |= 2;
            if (!self->child) self->child = new sub_1407481c0;
            self->child->sub_14074bcf0(from->child ? *from->child : *g_14178f4f0->child);
        }
    }
    sub_140af7270(&self->unknown, &from->unknown);
}
