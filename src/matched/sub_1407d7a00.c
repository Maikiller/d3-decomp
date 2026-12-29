extern "C" unsigned sub_14076f2f0(int, unsigned);
inline const unsigned &mn(const unsigned &a, const unsigned &b) { return a <= 4 ? a : b; }
extern "C" unsigned sub_1407d7a00(char *p) { return mn(sub_14076f2f0(0x10912, *(unsigned *)(p + 0x90)), 0xffffffff); }
