struct B0 { virtual ~B0() {} };
struct IOS : B0 { char d[0x18]; virtual ~IOS() {} };
struct IS : virtual IOS { __int64 n; virtual ~IS() {} };
struct OS : virtual IOS { virtual ~OS() {} };
struct IOSt : IS, OS { virtual ~IOSt(); };
IOSt::~IOSt() {}
