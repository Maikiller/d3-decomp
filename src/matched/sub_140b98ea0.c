extern char g_1414124b0;
struct sub_140b98e30 { sub_140b98e30(void *, int); ~sub_140b98e30(); };
struct Buffer : sub_140b98e30 {
    Buffer() : sub_140b98e30(&g_1414124b0, 0x10) {}
};
struct sub_140b98ea0 {
    Buffer member;
    sub_140b98ea0();
};
sub_140b98ea0::sub_140b98ea0() {}
