extern "C" void sub_140174030(void *, char *);
struct List { char *head, *tail; unsigned count; char extra[4]; void *alloc;
    __forceinline ~List() noexcept(false) {
        while (count) {
            char *node = head;
            head = *(char **)(node + 0x110);
            if (!head) tail = 0; else *(void **)(head + 0x108) = 0;
            --count;
            sub_140174030(alloc, node);
        }
    } };
struct sub_1408d4540 { List list; ~sub_1408d4540() noexcept(false); };
sub_1408d4540::~sub_1408d4540() noexcept(false) {}
