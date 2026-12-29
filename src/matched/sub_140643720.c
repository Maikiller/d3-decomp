struct sub_14017db80 { __int64 data[3]; ~sub_14017db80(); };
struct sub_140636630 {
    void *type;
    sub_14017db80 body;
    sub_140636630();
};
extern "C" void sub_1406418a0(void *, int, sub_140636630 *);
extern "C" void sub_140643720(void *p) {
    sub_140636630 msg;
    sub_1406418a0(p, 1, &msg);
}
