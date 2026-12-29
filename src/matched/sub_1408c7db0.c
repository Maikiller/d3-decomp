struct sub_1408c7d40 { char d[0x60]; ~sub_1408c7d40(); };
struct List { sub_1408c7d40 items[0x14]; };
struct sub_1408c7db0 {
    char pad[0x158];
    List list;
    ~sub_1408c7db0();
};
sub_1408c7db0::~sub_1408c7db0() {}
