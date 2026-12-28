extern "C" int sub_140120230(void *);
extern "C" void sub_140175470(void *);
struct Block {
    void *meta;
    void (*destroy)(void *);
    char data[0x8];
};
struct Ref {
    Block *ptr;
    ~Ref() {
        if (ptr) {
            if (!sub_140120230((char *)ptr + 0x10)) {
                Block *block = ptr;
                block->destroy((char *)block + 0x18);
                sub_140175470(block);
            }
            ptr = 0;
        }
    }
};
struct sub_14019ed90 { Ref r; ~sub_14019ed90(); };
sub_14019ed90::~sub_14019ed90() {}
