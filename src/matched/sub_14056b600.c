#pragma code_seg(".aux")
extern "C" void sub_140175be0(void *);
template<int Size> struct Buffer {
    char data[Size];
    __forceinline ~Buffer() {
        if (*(__int64 *)(data + 0x10) >= 0)
            sub_140175be0(*(void **)data);
    }
};
struct sub_14056b600 {
    Buffer<0x28> first, second;
    Buffer<0x30> third, fourth;
    ~sub_14056b600();
};
#pragma code_seg()
sub_14056b600::~sub_14056b600() {}
