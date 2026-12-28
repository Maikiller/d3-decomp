struct sub_140b1cec0 { sub_140b1cec0(void *); ~sub_140b1cec0(); void *p; };
struct Owner { sub_140b1cec0 sub_140ad8550(void *); };
sub_140b1cec0 Owner::sub_140ad8550(void *a) { return sub_140b1cec0(a); }
