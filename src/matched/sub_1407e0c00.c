struct sub_14017dac0 {
    sub_14017dac0(const char *);
    ~sub_14017dac0();
};

extern char g_140fc6ead[], g_1410bac40[], g_1410bac68[];
extern char g_1410bac90[], g_1410bacb8[], g_1410bace0[];

sub_14017dac0 sub_1407e0c00(int index)
{
    switch (index) {
    case 0: return g_1410bac40;
    case 1: return g_1410bac68;
    case 2: return g_1410bac90;
    case 3: return g_1410bacb8;
    case 4: return g_1410bace0;
    default: return g_140fc6ead;
    }
}
