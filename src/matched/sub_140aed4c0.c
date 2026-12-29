struct Field { char pad[0x34]; char is_extension; };
struct Symbol { int type; Field *field; };
struct Tables { Symbol sub_140aed2e0(const void *, const void *) const; };
Field *sub_140aed4c0(const char *self, const void *name) {
    Symbol s = (*(const Tables **)(self + 0x20))->sub_140aed2e0(self, name);
    if (s.type == 2 && s.field->is_extension) return s.field;
    return 0;
}
