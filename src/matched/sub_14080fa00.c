extern "C" char g_1410c0728;
struct sub_140af5fe0 { char data[0x8]; ~sub_140af5fe0(); };
struct sub_140af6cf0 { char data[0x10]; ~sub_140af6cf0(); };
struct sub_14056ae80 { char data[0x18]; ~sub_14056ae80(); };
struct Owner : sub_140af5fe0 {
    sub_140af6cf0 base;
    sub_14056ae80 a;
    sub_14056ae80 b;
    char gap[8];
    sub_14056ae80 c;
    ~Owner();
};
extern void sub_140828060(void *);
Owner::~Owner() { *(void **)this = &g_1410c0728; sub_140828060(this); }
