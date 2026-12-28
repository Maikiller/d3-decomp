struct Tag {};
void sub_140439370(void *, void *, Tag);
void sub_140175be0(void *);
struct A { char d[72]; };
struct V {
    A *data; __int64 count, cap;
    ~V();
};
V::~V()
{
    sub_140439370(data, data + count, Tag());
    if (cap >= 0) {
        sub_140175be0(data);
        data = 0;
    }
}
