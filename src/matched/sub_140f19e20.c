struct sub_1402ae450 { char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 {
    sub_140ad10f0(int, const char *, int);
    sub_140ad10f0 &sub_140ad1360(const char *);
};
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
extern "C" void sub_140af7270(void *,const void *);
extern "C" char g_141218690[], g_14108b940[];
inline bool has_bit(const char *bits,int i)
{
    return (((const unsigned *)bits)[i/32] & (1u << (i%32))) != 0;
}
extern "C" void *sub_140175460(size_t);
extern "C" char *g_1418726d8;
struct sub_140968b30 {
    char data[0x78];
    void *operator new(size_t n) { return sub_140175460(n); }
    void operator delete(void *);
    sub_140968b30();
    void sub_140969200(const sub_140968b30 &);
};
struct sub_14095b5e0 {
    char data[0x30];
    void *operator new(size_t n) { return sub_140175460(n); }
    void operator delete(void *);
    sub_14095b5e0();
    void sub_14095e510(const sub_14095b5e0 &);
};
extern "C" void sub_140f19e20(char *self,const char &from)
{
    !(&from == self) ? (void)0 : LogFinisher().sub_140ad1230(
        sub_140ad10f0(3,g_141218690,0xd45).sub_140ad1360(g_14108b940));
    if (*(const int *)(&from+0x10) & 0xff) {
        if (has_bit(&from+0x10,0)) {
            *(int *)(self+0x10) |= 0x1;
            sub_140968b30 *m = *(sub_140968b30 **)(self+0x18);
            if (!m) *(sub_140968b30 **)(self+0x18) = m = new sub_140968b30;
            const sub_140968b30 *s = *(sub_140968b30 *const *)(&from+0x18);
            m->sub_140969200(s ? *s : **(sub_140968b30 **)(g_1418726d8+0x18));
        }
        if (has_bit(&from+0x10,1)) {
            int value = *(const int *)(&from+0x28);
            *(int *)(self+0x10) |= 0x2;
            *(int *)(self+0x28) = value;
        }
        if (has_bit(&from+0x10,2)) {
            *(int *)(self+0x10) |= 0x4;
            sub_14095b5e0 *m = *(sub_14095b5e0 **)(self+0x20);
            if (!m) *(sub_14095b5e0 **)(self+0x20) = m = new sub_14095b5e0;
            const sub_14095b5e0 *s = *(sub_14095b5e0 *const *)(&from+0x20);
            m->sub_14095e510(s ? *s : **(sub_14095b5e0 **)(g_1418726d8+0x20));
        }
    }
    sub_140af7270(self+0x8,&from+0x8);
}
