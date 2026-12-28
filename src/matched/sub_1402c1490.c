extern void sub_140175be0(void *);

struct Array {
    void *data;
    __int64 count, capacity;
    ~Array();
};

Array::~Array()
{
    if (capacity >= 0)
        sub_140175be0(data);
}
