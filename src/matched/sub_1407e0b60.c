struct sub_14017dac0 {
    sub_14017dac0(const char *);
    ~sub_14017dac0();
};

extern char g_140fc6ead[], g_1410bad08[], g_1410bad30[];
extern char g_1410bad58[], g_1410bad80[], g_1410bada8[];

sub_14017dac0 sub_1407e0b60(int index)
{
    switch (index) {
    case 0: return g_1410bad08;
    case 1: return g_1410bad30;
    case 2: return g_1410bad58;
    case 3: return g_1410bad80;
    case 4: return g_1410bada8;
    default: return g_140fc6ead;
    }
}
