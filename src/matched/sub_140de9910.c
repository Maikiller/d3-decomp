typedef unsigned __int64 Size;
struct List { void **items; Size count; char *start; Size length; };
struct It { List *owner; char *pos; };
struct Tag {};
extern "C" void sub_140de9040(It *, It *, Tag);
extern "C" void sub_140175be0(void *);
struct sub_140de9910 : List { ~sub_140de9910(); It begin() { It i = {this, start}; return i; } It end() { It i = {this, start + length}; return i; } };
sub_140de9910::~sub_140de9910()
{
    char *s = start;
    It e = {this, s + length};
    It b = {this, s};
    sub_140de9040(&b, &e, Tag());
    for (Size i = 0; i < count; ++i)
        sub_140175be0(items[i]);
    sub_140175be0(items);
}
