extern "C" void* sub_140c743c2(void*, long, void*, void*, int);
extern char g_141432380[]; extern char g_14144d460[];
struct sub_1402ae450{ char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450{ sub_140ad10f0(int, const char*, int); sub_140ad10f0& sub_140ad1360(const char*); };
typedef sub_140ad10f0 LogMessage;
struct LogFinisher{ void sub_140ad1230(sub_140ad10f0&); };
struct M{ void sub_140f31da0(void*); };
void sub_140b013c0(void*, void*);
void sub_140f31ec0(M* self, void* from){
 !(from==self) ? (void)0 : LogFinisher().sub_140ad1230(LogMessage(0x3,"D:\\BuildServer-Dev\\1\\work\\code\\branches\\2_8_0\\build\\package_cache\\bgs-sdk\\6.5.1\\src\\low\\pb\\client\\api\\client\\v2\\authentication_listener.pb.cc",0x276).sub_140ad1360("CHECK failed: (&from) != (this): "));
 void* src=sub_140c743c2(from,0,g_141432380,g_14144d460,0);
 if(src==0) sub_140b013c0(from,self); else self->sub_140f31da0(src);
}
