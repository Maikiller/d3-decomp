typedef unsigned __int64 Size;
struct List { void **items; Size count; char *start; Size length; };
struct It { List *owner; char *pos; };
struct Tag {};
extern "C" void sub_1405dd530(It *, It *, Tag);
extern "C" void sub_140175be0(void *);
struct sub_1405dd6a0 : List { ~sub_1405dd6a0(); It begin() { It i = {this, start}; return i; } It end() { It i = {this, start + length}; return i; } };
sub_1405dd6a0::~sub_1405dd6a0()
{
    char *s = start;
    It e = {this, s + length};
    It b = {this, s};
    sub_1405dd530(&b, &e, Tag());
    for (Size i = 0; i < count; ++i)
        sub_140175be0(items[i]);
    sub_140175be0(items);
}
