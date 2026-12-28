extern "C" void sub_14020be40(void *);
struct Value {
    long long words[4];
    ~Value() { sub_14020be40(this); }
};
extern "C" Value sub_14049e7c0();
extern "C" void sub_140520690(const char *,int,const Value &,int);
extern "C" void sub_140341e20(int n) {
    sub_140520690("Error_GameTeam_ReadyCheck",n,sub_14049e7c0(),0);
}
