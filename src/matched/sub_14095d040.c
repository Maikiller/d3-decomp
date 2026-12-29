struct sub_1402ae450 { char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 {
    sub_140ad10f0(int, const char *, int);
    sub_140ad10f0 &sub_140ad1360(const char *);
};
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
extern "C" void sub_140af7270(void *,const void *);
extern "C" char g_14112cd50[], g_14108b940[];
inline bool has_bit(const char *bits,int i)
{
    return (((const unsigned *)bits)[i/32] & (1u << (i%32))) != 0;
}
extern "C" void *sub_140175460(size_t);
extern "C" char *g_141808800;
struct sub_14092f390 {
    char data[0x28];
    void *operator new(size_t n) { return sub_140175460(n); }
    void operator delete(void *);
    sub_14092f390();
    void sub_14092f7d0(const sub_14092f390 &);
};
struct sub_14095b360 {
    char data[0x90];
    void *operator new(size_t n) { return sub_140175460(n); }
    void operator delete(void *);
    sub_14095b360();
    void sub_14095d4d0(const sub_14095b360 &);
};
extern "C" void sub_14095d040(char *self,const char &from)
{
    !(&from == self) ? (void)0 : LogFinisher().sub_140ad1230(
        sub_140ad10f0(3,g_14112cd50,0x58c).sub_140ad1360(g_14108b940));
    if (*(const int *)(&from+0x10) & 0xff) {
        if (has_bit(&from+0x10,0)) {
            *(int *)(self+0x10) |= 0x1;
            sub_14092f390 *m = *(sub_14092f390 **)(self+0x18);
            if (!m) *(sub_14092f390 **)(self+0x18) = m = new sub_14092f390;
            const sub_14092f390 *s = *(sub_14092f390 *const *)(&from+0x18);
            m->sub_14092f7d0(s ? *s : **(sub_14092f390 **)(g_141808800+0x18));
        }
        if (has_bit(&from+0x10,1)) {
            int value = *(const int *)(&from+0x28);
            *(int *)(self+0x10) |= 0x2;
            *(int *)(self+0x28) = value;
        }
        if (has_bit(&from+0x10,2)) {
            *(int *)(self+0x10) |= 0x4;
            sub_14095b360 *m = *(sub_14095b360 **)(self+0x20);
            if (!m) *(sub_14095b360 **)(self+0x20) = m = new sub_14095b360;
            const sub_14095b360 *s = *(sub_14095b360 *const *)(&from+0x20);
            m->sub_14095d4d0(s ? *s : **(sub_14095b360 **)(g_141808800+0x20));
        }
    }
    sub_140af7270(self+0x8,&from+0x8);
}
