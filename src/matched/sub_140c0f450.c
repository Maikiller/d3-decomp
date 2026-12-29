#include <new>
typedef unsigned __int64 Size;
struct Entry { char bytes[0x21]; };
extern "C" void *sub_140c0f450(char *p, Size n) {
    typedef void *(*Alloc)(void *,Size,int);
    void *mem = (*(Alloc *)(*(char **)p + 0x20))(p, n * sizeof(Entry), 1);
    if (!mem) return 0;
    return new (mem) Entry[n]();
}
