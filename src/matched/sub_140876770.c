extern "C" char g_1410cc4a0;
struct sub_140af5fe0 { char data[0x8]; ~sub_140af5fe0(); };
struct sub_140af6cf0 { char data[0x10]; ~sub_140af6cf0(); };
struct sub_14071ec70 { char data[0x18]; ~sub_14071ec70(); };
struct Owner : sub_140af5fe0 {
    sub_140af6cf0 base;
    sub_14071ec70 a;
    ~Owner();
};
Owner::~Owner() { *(void **)this = &g_1410cc4a0; }
