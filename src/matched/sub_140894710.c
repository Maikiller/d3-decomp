extern "C" void *sub_140175460(unsigned __int64);
typedef unsigned __int64 u64;
struct Pair { unsigned first; bool second; __forceinline Pair(unsigned a, bool b) : first(a), second(b) {} };
struct Input {
    void *p0;
    const unsigned char *buffer_;
    const unsigned char *buffer_end_;
    int total_bytes_read_;
    int overflow_;
    unsigned last_tag_;
    bool legitimate_message_end_;
    bool aliasing_;
    int current_limit_;
    int buffer_size_after_limit_;
    unsigned sub_140af7c00();
    bool sub_140b04c80(unsigned tag, void *unknown);
    __forceinline Pair ReadTag() {
        if (buffer_ < buffer_end_) {
            if ((signed char)buffer_[0] > 0) { unsigned v = last_tag_ = buffer_[0]; ++buffer_; return Pair(v, true); }
        }
        last_tag_ = sub_140af7c00();
        return Pair(last_tag_, last_tag_ - 1 < 0x7f);
    }
    __forceinline bool ExpectTag(unsigned char e) {
        if (buffer_ < buffer_end_ && buffer_[0] == e) { ++buffer_; return true; }
        return false;
    }
    __forceinline bool ExpectAtEnd() {
        if (buffer_ == buffer_end_ && ((buffer_size_after_limit_ != 0) || (total_bytes_read_ == current_limit_))) {
            last_tag_ = 0; legitimate_message_end_ = true; return true;
        }
        return false;
    }
    bool sub_140af7d80(unsigned *);
    __forceinline bool ReadVarint32(unsigned *value) {
        if (buffer_ < buffer_end_ && *buffer_ < 0x80) { *value = *buffer_; ++buffer_; return true; }
        return sub_140af7d80(value);
    }
};
struct sub_1407483d0 { char d[0x50]; sub_1407483d0(); void *operator new(u64 n) { return sub_140175460(n); } void operator delete(void *); };
bool sub_14088a230(Input *, sub_1407483d0 *);
#define U(p,o) (*(unsigned*)((char*)(p)+(o)))
inline sub_1407483d0 *mut_a(char *s) { U(s,0x10) |= 0x1; sub_1407483d0 *p = *(sub_1407483d0 **)(s+0x18); if (!p) { p = new sub_1407483d0; *(sub_1407483d0 **)(s+0x18) = p; } return p; }
inline int field_number(unsigned tag) { return static_cast<int>(tag >> 3); }
#define DO_(E) if (!(E)) return false
extern "C" bool sub_140894710(char *self, Input *input) {
    unsigned tag;
    for (;;) {
        Pair t = input->ReadTag();
        tag = t.first;
        if (!t.second) goto handle_unusual;
        switch (field_number(tag)) {
        case 1:
            if (tag != 10) goto handle_unusual;
            DO_(sub_14088a230(input, mut_a(self)));
            if (input->ExpectTag(0x10)) goto parse_b;
            break;
        case 2:
            if (tag != 0x10) goto handle_unusual;
        parse_b:
            DO_(input->ReadVarint32((unsigned *)(self + 0x20)));
            U(self,0x10) |= 0x2;
            if (input->ExpectAtEnd()) return true;
            break;
        default:
        handle_unusual:
            if (tag == 0 || (tag & 7) == 4) return true;
            DO_(input->sub_140b04c80(tag, self + 8));
            break;
        }
    }
}
