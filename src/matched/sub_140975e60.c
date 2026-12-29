struct sub_1402ae450 { char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 {
    sub_140ad10f0(int, const char *, int);
    sub_140ad10f0 &sub_140ad1360(const char *);
};
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
extern "C" void sub_140af7270(void *,const void *);
extern "C" char g_1411307b0[], g_14108b940[];
inline bool has_bit(const char *bits,int i)
{
    return (((const unsigned *)bits)[i/32] & (1u << (i%32))) != 0;
}
extern "C" void *sub_140175460(size_t);
extern "C" char *g_141808be8;
struct sub_140971be0 {
    char data[0x40];
    void *operator new(size_t n) { return sub_140175460(n); }
    void operator delete(void *);
    sub_140971be0();
    void sub_140975a20(const sub_140971be0 &);
};
struct sub_140971c40 {
    char data[0x20];
    void *operator new(size_t n) { return sub_140175460(n); }
    void operator delete(void *);
    sub_140971c40();
    void sub_140975ca0(const sub_140971c40 &);
};
extern "C" void sub_140975e60(char *self,const char &from)
{
    !(&from == self) ? (void)0 : LogFinisher().sub_140ad1230(
        sub_140ad10f0(3,g_1411307b0,0x5c2).sub_140ad1360(g_14108b940));
    if (*(const int *)(&from+0x10) & 0xff) {
        if (has_bit(&from+0x10,0)) {
            *(int *)(self+0x10) |= 0x1;
            sub_140971be0 *m = *(sub_140971be0 **)(self+0x18);
            if (!m) *(sub_140971be0 **)(self+0x18) = m = new sub_140971be0;
            const sub_140971be0 *s = *(sub_140971be0 *const *)(&from+0x18);
            m->sub_140975a20(s ? *s : **(sub_140971be0 **)(g_141808be8+0x18));
        }
        if (has_bit(&from+0x10,1)) {
            *(int *)(self+0x10) |= 0x2;
            sub_140971c40 *m = *(sub_140971c40 **)(self+0x20);
            if (!m) *(sub_140971c40 **)(self+0x20) = m = new sub_140971c40;
            const sub_140971c40 *s = *(sub_140971c40 *const *)(&from+0x20);
            m->sub_140975ca0(s ? *s : **(sub_140971c40 **)(g_141808be8+0x20));
        }
        if (has_bit(&from+0x10,2)) {
            __int64 value = *(const __int64 *)(&from+0x28);
            *(int *)(self+0x10) |= 0x4;
            *(__int64 *)(self+0x28) = value;
        }
    }
    sub_140af7270(self+0x8,&from+0x8);
}
