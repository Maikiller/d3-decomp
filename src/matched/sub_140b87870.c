extern char g_1414124c8[];
struct sub_140b86b20 {
    sub_140b86b20(char *,int);
    ~sub_140b86b20();
};
struct Storage {
    sub_140b86b20 data;
    Storage() : data(g_1414124c8,0x10) {}
    ~Storage() {}
};
struct sub_140b87870 {
    char *first, *second;
    Storage member;
    sub_140b87870();
};
sub_140b87870::sub_140b87870() : first(0), second(0), member() {}
