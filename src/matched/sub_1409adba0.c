extern "C" { extern char g_141040130[], g_141040b70[]; void sub_1409ad940_(); }
struct sub_1402ae450 { char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 { sub_140ad10f0(int, const char *, int); sub_140ad10f0 &sub_140ad1360(const char *); };
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
struct Pool { void *data; int size; };
extern "C" { void sub_140ad2770(Pool *, int); void *sub_1409ad940(Pool *); void *sub_1401bf7c0(Pool *, int); void sub_1409b04c0(void *, void *); }
inline void Merge(void *from, void *to) { sub_1409b04c0(to, from); }
extern "C" void sub_1409adba0(Pool *self, Pool *other) {
    !(other == self) ? (void)0 : LogFinisher().sub_140ad1230(sub_140ad10f0(3, g_141040130, 0x39b).sub_140ad1360(g_141040b70));
    sub_140ad2770(self, self->size + other->size);
    for (int i = 0; i < other->size; i++)
        Merge(sub_1401bf7c0(other, i), sub_1409ad940(self));
}
