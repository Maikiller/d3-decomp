extern "C" void sub_140174030(void *, char *);
struct List { char *head, *tail; unsigned count; char extra[4]; void *alloc;
    __forceinline ~List() noexcept(false) {
        while (count) {
            char *node = head;
            head = *(char **)(node + 0x20);
            if (!head) tail = 0; else *(void **)(head + 0x18) = 0;
            --count;
            sub_140174030(alloc, node);
        }
    } };
struct sub_14083b170 { List list; ~sub_14083b170() noexcept(false); };
sub_14083b170::~sub_14083b170() noexcept(false) {}
