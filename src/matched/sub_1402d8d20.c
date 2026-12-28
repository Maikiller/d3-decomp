inline void *operator new(unsigned __int64, void *p) { return p; }
struct sub_1402d9cb0 { char d[0x58]; sub_1402d9cb0(const sub_1402d9cb0 &); ~sub_1402d9cb0(); };
struct sub_14051f540 { char d[0xb0]; sub_14051f540(const sub_14051f540 &); ~sub_14051f540(); };
struct T { sub_1402d9cb0 a; sub_14051f540 b; };
extern "C" T *sub_1402d8d20(T *first, T *last, T *dest) {
    for (; first != last; ++first, ++dest)
        new (dest) T(*first);
    return dest;
}
