extern "C" {
extern char g_1410892b0, g_141089318, g_141167bf0;
void sub_1403ed140(void *);
void sub_140b170d0(void *);

void sub_140ada3b0(void *);
}

#pragma code_seg(".aux")
struct Fields {
    char data[0x10];
    Fields() { sub_1403ed140(this); }
    ~Fields();
};
struct Extra { char state[0x20]; Extra() { sub_140ada3b0(this); } ~Extra(); };
struct Message {
    void *volatile table;
    Extra extra;
    Fields fields;
    void *first, *second;
    int flags;

    Message();
};

inline void *initTable(void *volatile *slot) {
    *slot = &g_1410892b0;
    *slot = &g_141089318;
    return &g_141167bf0;
}

#pragma code_seg()
Message::Message() : table(initTable(&table)) {
    first = 0;
    second = 0;
    flags = 0;
    sub_140b170d0(this);
}
