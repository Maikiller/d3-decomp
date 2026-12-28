struct sub_140538ef0 { sub_140538ef0(void *); ~sub_140538ef0(); void *p; };
struct Owner { sub_140538ef0 sub_1405393c0(); };
sub_140538ef0 Owner::sub_1405393c0() { return sub_140538ef0(this); }
