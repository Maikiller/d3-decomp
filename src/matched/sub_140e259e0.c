extern void *vt_141202688[];
struct MemberBase { ~MemberBase(); };
struct Member : MemberBase { char data[8]; ~Member() {} };
struct Base { void **vt; char pad[0x20]; ~Base(); };
struct sub_140e259e0 : Base { Member member; ~sub_140e259e0(); };
sub_140e259e0::~sub_140e259e0() { vt = vt_141202688; }
