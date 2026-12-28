extern "C" void* sub_14017de10(void*, const char*, int); extern "C" int sub_140745090(void*, int); extern "C" void sub_14017db80(void*);
struct S_14017db00 { S_14017db00(); ~S_14017db00(){ sub_14017db80(this); } char c[0x18]; };
int sub_1407f2e00(int n){ return sub_140745090(sub_14017de10(&S_14017db00(), "BlackSmith_Train_Level%d", n), 0x20); }
