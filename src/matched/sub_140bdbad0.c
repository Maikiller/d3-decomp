extern "C" char g_141179710[];
struct sub_140bdb9e0 { sub_140bdb9e0(); };
struct Base { ~Base(); };
struct sub_140bdbad0 : Base {
    char *table;
    void *owner;
    sub_140bdb9e0 member;
    sub_140bdbad0(void *);
};
sub_140bdbad0::sub_140bdbad0(void *value) : table(g_141179710), owner(value) {}
