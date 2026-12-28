typedef unsigned __int64 Size;
struct List { void **items; Size count; char *start; Size length; };
struct It { List *owner; char *pos; };
struct Tag {};
extern "C" void sub_140909830(It *, It *, Tag);
extern "C" void sub_140175be0(void *);
struct sub_140909fe0 : List { ~sub_140909fe0(); It begin() { It i = {this, start}; return i; } It end() { It i = {this, start + length}; return i; } };
sub_140909fe0::~sub_140909fe0()
{
    char *s = start;
    It e = {this, s + length};
    It b = {this, s};
    sub_140909830(&b, &e, Tag());
    for (Size i = 0; i < count; ++i)
        sub_140175be0(items[i]);
    sub_140175be0(items);
}
