extern "C" char g_14117f8f8[];
struct sub_140b78050 { char data[0x10]; ~sub_140b78050(); };
struct sub_140b86c00 { ~sub_140b86c00(); };
struct Holder : sub_140b86c00 { ~Holder() {} };
struct sub_140bfd900 {
    void *table, *owner;
    sub_140b78050 first;
    Holder second;
    ~sub_140bfd900();
};
sub_140bfd900::~sub_140bfd900() { table = g_14117f8f8; }
