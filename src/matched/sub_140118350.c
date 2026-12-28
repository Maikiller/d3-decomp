typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;
typedef __int64 i64;typedef unsigned __int64 u64;
char _InterlockedOr8(char volatile *, char);
#pragma intrinsic(_InterlockedOr8)
void sub_140118350(char **s, int i)
{
    _InterlockedOr8(*s + (i >> 3), (char)(1 << (i & 7)));
}
