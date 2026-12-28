#pragma code_seg(".aux")
struct V{virtual ~V(); virtual void x();};
struct I:virtual V{int a,b; __forceinline virtual ~I(){}};
struct O:virtual V{__forceinline virtual ~O(){}};
struct IO:I,O{virtual ~IO();};
#pragma code_seg(".text$mn")
IO::~IO(){}
