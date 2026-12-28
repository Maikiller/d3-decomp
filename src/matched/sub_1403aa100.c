extern "C" void sub_140174030(void *, char *);
struct List { char *head, *tail; unsigned count; char extra[4]; void *alloc;
    __forceinline ~List() noexcept(false) {
        while (count) {
            char *node = head;
            head = *(char **)(node + 0x38);
            if (!head) tail = 0; else *(void **)(head + 0x30) = 0;
            --count;
            sub_140174030(alloc, node);
        }
    } };
struct sub_1403aa100 { List list; ~sub_1403aa100() noexcept(false); };
sub_1403aa100::~sub_1403aa100() noexcept(false) {}
