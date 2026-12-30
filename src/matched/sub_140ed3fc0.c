struct sub_140ed4030 { void *data[4]; sub_140ed4030(); ~sub_140ed4030(); };
struct sub_140ed3f90 { void *data[4]; sub_140ed3f90(); ~sub_140ed3f90(); };
struct sub_140ed4060 { sub_140ed4060(); ~sub_140ed4060(); };
struct sub_140ed3fc0 : sub_140ed4030 {
    sub_140ed3f90 first, second;
    sub_140ed4060 last;
    sub_140ed3fc0();
};
sub_140ed3fc0::sub_140ed3fc0() {}
