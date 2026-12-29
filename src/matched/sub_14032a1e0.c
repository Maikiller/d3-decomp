extern char g_140fece10[], g_1410453f8[];
int sub_140701fe0(int);
char *sub_14036fb10();
void sub_14017db80(void*);
void sub_14017dba0(void*, const void*);
struct String {
    char data[0x18];
    ~String() {
        sub_14017db80(this);
    }
    void operator = (const String&other) {
        sub_14017dba0(this, &other);
    }
};
String sub_140701160(int, char*);
void sub_1401bc010(void*);
struct Tail {
    __int64 state[8];
    ~Tail() {
        sub_1401bc010(this);
    }
};
struct Message {
    char header[0x10];
    String title, subtitle, body, extra, footer;
    __int64 flags;
    Tail tail;
    Message();
};
void sub_1401bddd0(void*, Message*);
void sub_14032a1e0() {
    Message m;
    m.title = sub_140701160(sub_140701fe0(0x2e9), g_140fece10);
    m.body = sub_140701160(sub_140701fe0(0x310), g_1410453f8);
    sub_1401bddd0(*(void**)(sub_14036fb10()+0x28), &m);
}
