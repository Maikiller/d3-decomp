struct sub_14020b7b0 { char data[0x20]; ~sub_14020b7b0(); };
struct Message { sub_14020b7b0 data; ~Message() {} };
Message sub_14049e7c0();
extern "C" void sub_140520690(const char *, int, const Message &, int);
void sub_140341de0(void *, int id) {
    sub_140520690("Error_GameTeam_ReadyCheck_Respond", id, sub_14049e7c0(), 0);
}
