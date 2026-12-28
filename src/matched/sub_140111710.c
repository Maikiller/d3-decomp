struct sub_1401202b0 { void *value; sub_1401202b0(); ~sub_1401202b0(); };
struct Entry {
    void *first, *second;
    sub_1401202b0 a, b;
    void *data, *next, *prev;
    int count;
    char tail[8];
    Entry();
};

Entry::Entry()
{
    *(__int64 *)tail = 0;
    first = second = data = next = prev = 0;
    count = 0;
}
