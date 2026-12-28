extern "C" {
void *sub_140175460(unsigned __int64);
}
struct Input {
    void *vt;
    const unsigned char *buffer;
    const unsigned char *buffer_end;
    int total_bytes_read;
    int overflow;
    unsigned last_tag;
    bool legit;
    int current_limit;
    int after_limit;
    char pad[8];
    int depth;
    int depth_limit;
    unsigned sub_140af7c00();
    bool sub_140af7d80(unsigned *);
    int sub_140af7790(int);
    void sub_140af76c0(int);
};
struct sub_1409dc0f0 {
    char d[0x40];
    sub_1409dc0f0();
    bool sub_1409de050(Input *);
    void *operator new(unsigned __int64 n) { return sub_140175460(n); }
    void operator delete(void *);
};
bool sub_140b04c80(Input *, unsigned, void *);
struct Pair { unsigned first; bool second; };
__forceinline bool ReadVarint32(Input *in, unsigned *value) {
    if (in->buffer < in->buffer_end && *in->buffer < 0x80) {
        *value = *in->buffer;
        in->buffer++;
        return true;
    }
    return in->sub_140af7d80(value);
}
__forceinline bool ReadMessage(Input *in, sub_1409dc0f0 *value) {
    unsigned length;
    if (!ReadVarint32(in, &length)) return false;
    if (++in->depth > in->depth_limit) return false;
    int limit = in->sub_140af7790(length);
    if (!value->sub_1409de050(in)) return false;
    if (!in->legit) return false;
    in->sub_140af76c0(limit);
    if (in->depth > 0) in->depth--;
    return true;
}
bool sub_14098baf0(char *self, Input *in) {
    for (;;) {
        unsigned tag;
        if (in->buffer < in->buffer_end && (signed char)*in->buffer > 0) {
            tag = *in->buffer;
            in->last_tag = tag;
            in->buffer++;
        } else {
            unsigned t = in->sub_140af7c00();
            tag = t;
            in->last_tag = t;
            if (t - 1 >= 0x7f) goto handle_unusual;
        }
        switch ((int)(tag >> 3)) {
        case 1:
            if (tag != 0xa) goto handle_unusual;
            {
                *(unsigned *)(self + 0x10) |= 0x1;
                sub_1409dc0f0 *m = *(sub_1409dc0f0 **)(self + 0x18);
                if (!m) {
                    m = new sub_1409dc0f0;
                    *(sub_1409dc0f0 **)(self + 0x18) = m;
                }
                if (!ReadMessage(in, m)) return false;
            }
            if (in->buffer == in->buffer_end &&
                (in->after_limit != 0 || in->total_bytes_read == in->current_limit)) {
                in->last_tag = 0;
                in->legit = true;
                return true;
            }
            break;
        default:
        handle_unusual:
            if (tag == 0 || (tag & 0x7) == 4) return true;
            if (!sub_140b04c80(in, tag, self + 0x8)) return false;
            break;
        }
    }
}
