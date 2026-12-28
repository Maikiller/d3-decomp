extern "C" {
extern char g_1410892b0, g_141089318, g_1410bce88;
void sub_1403ed140(void *);
void sub_140751cd0(void *);
void sub_1407fd430(void *, void *);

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

    Message(void *source);
};

inline void *initTable(void *volatile *slot) {
    *slot = &g_1410892b0;
    *slot = &g_141089318;
    return &g_1410bce88;
}

#pragma code_seg()
Message::Message(void *source) : table(initTable(&table)) {
    first = 0;
    second = 0;
    flags = 0;
    sub_140751cd0(this);
    sub_1407fd430(this, source);
}
