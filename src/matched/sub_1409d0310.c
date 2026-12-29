static unsigned char has(unsigned value, unsigned bit) {
    return (value & (1u << bit)) != 0;
}
struct sub_1402ae450 {
    char data[0x40];
    ~sub_1402ae450();
};
struct sub_140ad10f0 : sub_1402ae450 {
    sub_140ad10f0(int, const char *, int);
    sub_140ad10f0 &sub_140ad1360(const char *);
};
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
extern char g_14113e450[], g_14108b940[];
extern void sub_140af7270(void *, void *);
struct sub_1409ae0e0 { char data[0x20]; sub_1409ae0e0(); };
extern void *operator new(unsigned __int64) throw();
extern void operator delete(void *) throw();
extern void sub_1409b04c0(void *, void *);
extern char *g_141809bc0;
void sub_1409d0310(char *self, char *from) {
    from != self ? (void)0 : LogFinisher().sub_140ad1230(
        sub_140ad10f0(3, g_14113e450, 0x42c).sub_140ad1360(g_14108b940));
    unsigned *flags = (unsigned *)(from + 0x10);
    int *dest = (int *)(self + 0x10);
    if (*flags & 0xffu) {
        if (has(*flags, 0)) {
            *dest |= 1;
            void **slot = (void **)(self + 0x18);
            if (!*slot) {
                sub_1409ae0e0 *created = new sub_1409ae0e0;
                *slot = created;
            }
            void *src = *(void **)(from + 0x18);
            sub_1409b04c0(*slot, src ? src : *(void **)(g_141809bc0 + 0x18));
        }
        if (has(*flags, 1)) {
            int value = *(int *)(from + 0x20);
            *dest |= 2;
            *(int *)(self + 0x20) = value;
        }
        if (has(*flags, 2)) {
            int value = *(int *)(from + 0x24);
            *dest |= 4;
            *(int *)(self + 0x24) = value;
        }
    }
    sub_140af7270(self + 8, from + 8);
}
