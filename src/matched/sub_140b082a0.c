extern "C" {
extern char g_1410892b0, g_141089318, g_141168190;
void sub_1403ed140(void *);
void sub_140751cd0(void *);

}

#pragma code_seg(".aux")
struct Fields {
    char data[0x10];
    Fields() { sub_1403ed140(this); }
    ~Fields();
};

struct Message {
    void *volatile table;

    Fields fields;
    void *first, *second;
    int flags;

    Message();
};

inline void *initTable(void *volatile *slot) {
    *slot = &g_1410892b0;
    *slot = &g_141089318;
    return &g_141168190;
}

#pragma code_seg()
Message::Message() : table(initTable(&table)) {
    first = 0;
    second = 0;
    flags = 0;
    sub_140751cd0(this);
}
