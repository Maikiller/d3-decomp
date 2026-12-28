extern "C" void sub_140174030(void *, char *);
struct List { char *head, *tail; unsigned count; char extra[4]; void *alloc;
    __forceinline ~List() noexcept(false) {
        while (count) {
            char *node = head;
            head = *(char **)(node + 0x178);
            if (!head) tail = 0; else *(void **)(head + 0x170) = 0;
            --count;
            sub_140174030(alloc, node);
        }
    } };
struct sub_140363b60 { List list; ~sub_140363b60() noexcept(false); };
sub_140363b60::~sub_140363b60() noexcept(false) {}
