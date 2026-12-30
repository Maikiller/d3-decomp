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
extern char g_1418096f8, g_141139e10[], g_1410899e0[], g_141089a30[], g_141139e90[];
extern char * g_1418096c0;
extern char sub_140ad1680(), sub_140ad1670();
extern void sub_140ad19e0(int,int,char *), sub_140aee130(char *,int), sub_140af6660(const char *,void (*)()), sub_140ad16a0(void (*)());
extern void sub_1409b3f20(), sub_1409b3f50();
extern "C" void *sub_140175460(unsigned __int64);
struct sub_1409b31d0 {
    sub_1409b31d0();
    void *operator new(unsigned __int64) { return sub_140175460(0x30); }
    void operator delete(void *);
};
void sub_1409b3ba0() {
    if (g_1418096f8 != 0) return;
    g_1418096f8 = 1;
    sub_140ad1680() ? (void)0 : LogFinisher().sub_140ad1230(sub_140ad10f0(3,g_141139e10,0x58).sub_140ad1360(g_1410899e0));
    !sub_140ad1670() ? (void)0 : LogFinisher().sub_140ad1230(sub_140ad10f0(3,g_141139e10,0x59).sub_140ad1360(g_141089a30));
    sub_140ad19e0(0x1e9bf0,0x1e9bf0,g_141139e10);
    sub_140aee130(g_141139e90,0xa8);
    sub_140af6660("bgs/low/pb/client/semantic_version.proto",sub_1409b3f20);
    g_1418096c0 = (char *)new sub_1409b31d0;
    sub_140ad16a0(sub_1409b3f50);
}
