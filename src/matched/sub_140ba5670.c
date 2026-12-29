extern "C" char g_1411752f8[];
struct sub_140b78120 { char d[0x18]; ~sub_140b78120(); };
struct sub_140bcf240 { char d[0x180]; ~sub_140bcf240(); };
struct sub_140113190 { char d[8]; ~sub_140113190(); };
struct __declspec(novtable) sub_140ba5670 {
    void *vt; char pad[0x18];
    sub_140b78120 a; sub_140bcf240 b; sub_140113190 c;
    ~sub_140ba5670();
};
sub_140ba5670::~sub_140ba5670() { *(void **)this = g_1411752f8; }
