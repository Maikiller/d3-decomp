void sub_140175be0(void*) noexcept;
struct Str{ char* p; unsigned __int64 n; unsigned __int64 cap; char s[0x10]; ~Str(){ if(!(cap&0x8000000000000000ui64)) sub_140175be0(p); } };
struct O{ Str sub_140b51e60(); };
void sub_140b38f50(void*, const Str&);
void sub_140b30cf0(char** h){ char* o=*h; sub_140b38f50(o, ((O*)(o+0x588))->sub_140b51e60()); }
