struct S { ~S(); char p[0x20]; };
S sub_14049e7c0();
extern "C" void sub_140520690(const char *, int, const S &, int);
extern "C" void sub_14030c810(int id)
{
    if (id)
        sub_140520690("Error_Game_LeaveWithParty_Cancel", id, sub_14049e7c0(), 0);
}
