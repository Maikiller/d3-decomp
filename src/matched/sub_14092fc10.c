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
    unsigned sub_140af7c00();
};
bool sub_140b04c80(Input *, unsigned, void *);
bool sub_140af7880(Input *, void *);
bool sub_14092fc10(char *self, Input *in) {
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
            if (tag != 0x9) goto handle_unusual;
            if (!sub_140af7880(in, self + 0x18)) return false;
            *(unsigned *)(self + 0x10) |= 0x1;
            if (in->buffer < in->buffer_end && *in->buffer == 0x11) {
                in->buffer++;
                goto parse_second;
            }
            break;
        case 2:
            if (tag != 0x11) goto handle_unusual;
        parse_second:
            if (!sub_140af7880(in, self + 0x20)) return false;
            *(unsigned *)(self + 0x10) |= 0x2;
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
