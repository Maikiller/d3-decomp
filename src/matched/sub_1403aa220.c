typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
struct Q { float x, y, z, w; __forceinline Q() {} __forceinline Q(float X, float Y, float Z, float W) : x(X), y(Y), z(Z), w(W) {}
 Q mul(const Q &b) const; };
Q Q::mul(const Q &b) const { return Q(y * b.z - z * b.y + x * b.w + b.x * w, b.x * z - x * b.z + b.w * y + w * b.y, x * b.y - b.x * y + b.w * z + w * b.z, w * b.w - b.x * x - y * b.y - z * b.z); }
