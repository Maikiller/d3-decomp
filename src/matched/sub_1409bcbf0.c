extern "C" {
extern char g_1410892b0, g_141089318, g_14113b448;
void sub_1403ed140(void *);
void sub_1409bea80(void *);
void sub_1409bd3d0(void *, void *);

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
    return &g_14113b448;
}

#pragma code_seg()
Message::Message(void *source) : table(initTable(&table)) {
    first = 0;
    second = 0;
    flags = 0;
    sub_1409bea80(this);
    sub_1409bd3d0(this, source);
}
