extern "C" void sub_140175be0(void *);
struct Text { void *ptr; __int64 length; unsigned __int64 capacity; char data[16]; __forceinline ~Text() { if (!(capacity & 0x8000000000000000ULL)) sub_140175be0(ptr); } };
struct Owner { Text sub_140b542a0(bool); };
extern "C" void sub_140b38f50(void *, Text &);
extern "C" void sub_140b30fd0(char *p)
{
    char *owner = *(char **)p;
    sub_140b38f50(owner, ((Owner *)(owner + 0x588))->sub_140b542a0(*(bool *)(p + 0x8)));
}
