extern "C" void *sub_1401c96b0();
extern "C" int sub_1406ee570(void *);
extern "C" int sub_1406ee550();
extern "C" int sub_1407d50e0();
extern "C" int sub_1401c4fb0();
extern "C" void *sub_1401c4cc0();
extern "C" void sub_1404a33f0(int, void *, int, void *);
struct Msg { char hdr[8]; int id; };
extern "C" void sub_1401cea60(int id)
{
    if (sub_1406ee570(sub_1401c96b0()) == 1) {
        if (sub_1406ee550() && sub_1407d50e0()) return;
        if (sub_1401c4fb0()) {
            Msg m;
            m.id = id;
            sub_1404a33f0(0x1d9, &m, 0xc, sub_1401c4cc0());
        }
    }
}
