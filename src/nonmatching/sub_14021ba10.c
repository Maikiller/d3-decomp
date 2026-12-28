struct Message { char data[32]; ~Message() noexcept(false); };
extern "C" Message *sub_14049e7c0(Message *);
extern "C" void sub_140520690(void *, int, Message *, int);
extern "C" char g_140fecdc8;

extern "C" void sub_14021ba10(int id)
{
    if (!id) return;
    Message msg;
    sub_140520690(&g_140fecdc8, id, sub_14049e7c0(&msg), 0);
}
