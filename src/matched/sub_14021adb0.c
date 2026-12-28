struct Message { char data[32]; ~Message() noexcept(false); };
extern "C" Message *sub_14049e7c0(Message *);
extern "C" void sub_140520690(void *, int, Message *, int);
extern "C" char g_140fecca0;

extern "C" void sub_14021adb0(int id)
{
    Message msg;
    sub_140520690(&g_140fecca0, id, sub_14049e7c0(&msg), 0);
}
