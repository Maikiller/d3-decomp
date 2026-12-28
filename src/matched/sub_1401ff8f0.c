struct Buffer { void *table, *data; __int64 size, capacity; ~Buffer() noexcept(false); };
extern "C" char g_140fea7b0;
extern "C" void sub_140175be0(void *);

Buffer::~Buffer() noexcept(false)
{
    table = &g_140fea7b0;
    if (capacity >= 0) {
        sub_140175be0(data);
        data = 0;
    }
}
