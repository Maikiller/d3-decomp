extern "C" char g_14111ca28;
struct sub_140af5fe0 { ~sub_140af5fe0(); };
struct sub_140af6cf0 { ~sub_140af6cf0(); };
struct sub_14056ae80 { ~sub_14056ae80(); };
struct sub_1408e9080 : sub_140af5fe0 {
    char pad0[0x8 - 1];
    char pad1;
    sub_140af6cf0 a;
    char pad2[0x40 - 0x8 - 1];
    sub_14056ae80 b;
    ~sub_1408e9080();
};
sub_1408e9080::~sub_1408e9080()
{
    *(void **)this = &g_14111ca28;
}
