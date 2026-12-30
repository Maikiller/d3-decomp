struct Reader {
    __int64 data[4];
    Reader(void *, unsigned);
    ~Reader();
};
extern "C" void sub_1401141e0(Reader *, void *, unsigned);
extern "C" __int64 sub_140115d80(Reader *);
extern "C" void sub_140114560(Reader *);
inline Reader::Reader(void *p, unsigned n) { sub_1401141e0(this, p, n); }
inline Reader::~Reader() { sub_140114560(this); }
int sub_140eb4a10(void *p, unsigned n) {
    Reader reader(p, n * 8);
    return (int)sub_140115d80(&reader);
}
