extern "C" int sub_140120230(void *);
extern "C" void sub_140175470(void *);
struct Block {
    void (*invoke)(void *, int);
    void (*destroy)(void *);
    __int64 refs;
    char payload[1];
};
struct Ref {
    Block *ptr;
    Ref() : ptr(0) {}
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
struct sub_14020b7b0 { char data[0x20]; ~sub_14020b7b0(); };
struct Message { sub_14020b7b0 data; ~Message() {} };
Message sub_14049e7c0();
extern "C" void sub_140520690(const char *, int, const Message &, int);
extern "C" void *sub_1404a01a0(void *);
extern "C" bool sub_1406e8230(void *, void *);
void sub_140653530(char *p, void *arg, int code) {
    void *ctx = sub_1404a01a0(*(char * *)(p + 0x8));
    if (!sub_1406e8230(ctx, arg)) {
        Block *current = *(Block **)(p + 0x7e0);
        if (current && current->invoke) {
            Block *&slot = *(Block **)(p + 0x7e0);
            Ref ref;
            ref.ptr = slot;
            slot = 0;
            auto invoke = ref.ptr ? ref.ptr->invoke : nullptr;
            invoke((char *)ref.ptr + 0x18, code);
        } else if (code) {
            sub_140520690("Error_Hero_Delete", code, sub_14049e7c0(), 0);
        }
    }
}
