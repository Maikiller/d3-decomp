struct S { ~S(); char p[0x20]; };
S sub_14049e7c0();
extern "C" void sub_140520690(const char *, int, const S &, int);
extern "C" void sub_14030c8c0(int id)
{
    if (id)
        sub_140520690("Error_Friend_Invite_Decline", id, sub_14049e7c0(), 0);
}
