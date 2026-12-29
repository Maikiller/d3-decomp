struct Item { __int64 fields[2]; };
extern "C" void *sub_140111370(unsigned __int64);
extern "C" void *sub_140175460(unsigned __int64);
extern "C" void sub_140175be0(void *);
void sub_140141070(Item *, Item *, Item *);
extern "C" __declspec(noreturn) void sub_140113e30();
struct Vector;
extern "C" void sub_140160300(Vector *, Item *, unsigned __int64, unsigned __int64);
struct Vector { Item *begin, *end, *capacity; };
__forceinline Item *Allocate(unsigned __int64 n) {
    if (n > 0xfffffffffffffff)
        sub_140113e30();
    unsigned __int64 bytes = n * 0x10;
    if (!bytes)
        return 0;
    if (bytes >= 0x1000)
        return (Item *)sub_140111370(bytes);
    return (Item *)sub_140175460(bytes);
}
extern "C" void sub_140143890(Vector *p, const unsigned __int64 &capacity)
{
    unsigned __int64 count = p->end - p->begin;
    Item *data = Allocate(capacity);
    try {
        sub_140141070(p->begin, p->end, data);
    } catch (...) {
        // handler bytes are not compared; its body is a best guess
        sub_140175be0(data); p->capacity = p->begin + capacity;
        throw;
    }
    sub_140160300(p, data, count, capacity);
}
