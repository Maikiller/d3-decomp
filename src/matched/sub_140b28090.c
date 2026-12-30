extern "C" void *memcpy(void *,const void *,size_t);
#pragma intrinsic(memcpy)
struct String {
    char *data;
    unsigned __int64 size;
    unsigned __int64 capacity;
    char buffer[0x10];
    String(const String &);
    ~String();
    void sub_140176e10(unsigned __int64);
    __forceinline String(const char *str,size_t len)
    {
        size = 0;
        data = buffer;
        capacity = 0x800000000000000f;
        *data = 0;
        sub_140176e10(len);
        memcpy(data,str,len);
        data[len] = 0;
        size = len;
    }
};

struct sub_140b285b0 { char d[0x10]; sub_140b285b0(String, String); ~sub_140b285b0(); };
struct sub_140b28090 : sub_140b285b0 { sub_140b28090(); };
sub_140b28090::sub_140b28090()
    : sub_140b285b0(String("https://login-live-eu.web.blizzard.net/login/sso?ref=https://checkout-qa-eu.commerce.blz.dev/shop/blizzard-checkout/loading", 0x7b),
                    String("https://checkout-qa-eu.commerce.blz.dev/shop/blizzard-checkout/NavBar", 0x45)) {}
