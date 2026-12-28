void f(unsigned __int64 *a, unsigned __int64 b) {
    unsigned __int64 sum = *a + b;
    *a = (sum >> 32) + (sum < b ? 0x100000000ULL : 0);
}
