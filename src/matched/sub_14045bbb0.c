struct sub_140458520 { sub_140458520(void *); ~sub_140458520(); void *p; };
struct Owner { sub_140458520 sub_14045bbb0(); };
sub_140458520 Owner::sub_14045bbb0() { return sub_140458520(this); }
