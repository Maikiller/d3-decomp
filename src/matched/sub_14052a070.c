extern "C" { int sub_14080a450(void *); void sub_1407f8670(void *); }
struct Temp { char data[0x30]; ~Temp() { sub_1407f8670(this); } };
struct Source { Temp sub_140529a60(); };
extern "C" int sub_14080a450(void *);
extern "C" int sub_14052a070(Source *p)
{
    return sub_14080a450(&p->sub_140529a60());
}
