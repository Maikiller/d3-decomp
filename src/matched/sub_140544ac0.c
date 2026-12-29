extern "C" int sub_140544380(void *);
struct UIRef { char d[0x210]; };
extern "C" void sub_1401ba430(UIRef *, void *, const char *);
extern "C" int sub_14019cd20(UIRef *);
struct Button;
extern "C" Button *sub_140197c40(UIRef *);
#define V(n) virtual void v##n##0(); virtual void v##n##1(); virtual void v##n##2(); virtual void v##n##3(); virtual void v##n##4(); virtual void v##n##5(); virtual void v##n##6(); virtual void v##n##7();
struct Button {
    V(0) V(1) V(2) V(3) virtual void u0(); virtual void u1(); virtual void u2(); virtual void u3(); virtual void u4();
    virtual void Set(int);
};
extern "C" void sub_140544ac0(char *p, int value)
{
    if (sub_140544380(p)) {
        UIRef ok;
        sub_1401ba430(&ok, p + 0x98, "GuildInviteOkButton");
        if (sub_14019cd20(&ok))
            sub_140197c40(&ok)->Set(value);
        UIRef cancel;
        sub_1401ba430(&cancel, p + 0x98, "GuildInviteCancelButton");
        if (sub_14019cd20(&cancel))
            sub_140197c40(&cancel)->Set(value);
    }
}
