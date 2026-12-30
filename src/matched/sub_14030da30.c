struct sub_14017db80 { void *fields[3]; ~sub_14017db80(); };
struct sub_14017dac0 : sub_14017db80 {
    sub_14017dac0(const sub_14017dac0 &);
    unsigned __int64 sub_14017e180();
};
extern "C" int sub_14030da30(const sub_14017dac0 &s) {
    unsigned __int64 length = sub_14017dac0(s).sub_14017e180();
    return length <= 0x1f4;
}
