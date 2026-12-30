extern void sub_140af8770(void *, unsigned);
void sub_140af94e0(int field, int value, void *out) {
    sub_140af8770(out, field << 3);
    sub_140af8770(out, (value << 1) ^ (value >> 31));
}
