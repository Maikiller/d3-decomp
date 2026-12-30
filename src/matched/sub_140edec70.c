#define U(p,n) (*(unsigned *)((char *)(p) + (n)))
#define Q(p,n) (*(__int64 *)((char *)(p) + (n)))
struct sub_1402ae450 {
    char message[0x40];
    ~sub_1402ae450();
};
struct sub_140ad10f0 : sub_1402ae450 {
    sub_140ad10f0(int,const char *,int);
    sub_140ad10f0 &sub_140ad1360(const char *);
};
struct LogFinisher {
    void sub_140ad1230(sub_140ad10f0 &);
};
extern char g_14120e400[];
extern "C" void *sub_140175460(unsigned __int64);
struct sub_14092f390 {
    char fields[0x28];
    sub_14092f390();
    void sub_14092f7d0(const sub_14092f390 &);
    void *operator new(unsigned __int64) { return sub_140175460(sizeof(sub_14092f390)); }
};
extern char * g_141871cc8;
extern void sub_140af7270(char *,char *);
__forceinline bool has(const char *p, int i) { return (U(p,0x10) >> i) & 1; }
__forceinline void set28(char *p, __int64 v) { U(p,0x10) |= 4; Q(p,0x28) = v; }
__forceinline void merge(char * dst, char * src, int offset, int bit) {
    U(dst,0x10) |= bit;
    sub_14092f390 *&target = *(sub_14092f390 **)(dst+offset);
    if (!target) target = new sub_14092f390;
    sub_14092f390 *from = *(sub_14092f390 **)(src+offset);
    if (!from) from = *(sub_14092f390 **)(g_141871cc8+offset);
    target->sub_14092f7d0(*from);
}
void sub_140edec70(char * dst, char * src) {
    src != dst ? (void)0 : LogFinisher().sub_140ad1230(sub_140ad10f0(3,g_14120e400,0x40b).sub_140ad1360("CHECK failed: (&from) != (this): "));
    if (U(src,0x10) & 0xff) {
        if (has(src,0)) merge(dst,src,0x18,1);
        if (has(src,1)) merge(dst,src,0x20,2);
        if (has(src,2)) set28(dst, Q(src,0x28));
    }
    sub_140af7270(dst+0x8,src+0x8);
}
