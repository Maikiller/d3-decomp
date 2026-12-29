extern char g_1412018a0[];
struct sub_140e01710 { sub_140e01710(); ~sub_140e01710(); };
struct sub_140e16790 : sub_140e01710 { sub_140e16790(); };
sub_140e16790::sub_140e16790() {
    *(char **)this = g_1412018a0;
    *(unsigned char *)((char *)this + 0x150) = 0;
}
