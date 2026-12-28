extern "C" void sub_140175be0(void *);
#pragma code_seg(".aux")
struct Buffer {
    char data[0x28];
    __forceinline ~Buffer() {
        if (*(__int64 *)(data + 0x20) >= 0)
            sub_140175be0(*(void **)(data + 0x10));
    }
};
struct Pair { Buffer a, b; };
struct Owner { void *header; Pair pair; ~Owner(); };
#pragma code_seg()
Owner::~Owner() {}
