struct sub_140b1ce30 { sub_140b1ce30(void *); ~sub_140b1ce30(); void *p; };
struct Owner { sub_140b1ce30 sub_140ad8130(void *); };
sub_140b1ce30 Owner::sub_140ad8130(void *a) { return sub_140b1ce30(a); }
