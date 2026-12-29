struct Key { unsigned a, b, c, d; };
struct Range { unsigned __int64 offset; unsigned size; };
struct Hex { char d[0x28]; };
int sub_140be5e40(void *, Key *, Range *);
void sub_140b7a2a0(Hex *, const Key *);
const char *sub_140be2690(int);
void sub_140c1ad60(const char *, int, const char *, int, const char *, ...);
void sub_140b98010(int);
extern "C" const char g_141173000[];
void sub_140b96f00(char *self, const Key *key, unsigned __int64 offset, unsigned size) {
    struct { Range range; Key key; } req;
    req.key = *key;
    req.range.offset = offset;
    req.range.size = size;
    int err = sub_140be5e40(*(void **)(self + 0x38), &req.key, &req.range);
    if (err) {
        Hex hex;
        sub_140b7a2a0(&hex, key);
        sub_140c1ad60("tact", 4, "", 0, g_141173000, &hex, err, sub_140be2690(err));
    }
    sub_140b98010(err);
}
