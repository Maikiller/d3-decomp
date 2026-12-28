typedef struct { float x, y, z; } V;
extern V *sub_1405ab8a0(const float *, V *, const V *);
void sub_140eabe70(const float *r, V *o1, V *o2, V *o3)
{
    V ret, v;
    v.x = r[7]; v.y = 0.0f; v.z = 0.0f;
    *o1 = *sub_1405ab8a0(r, &ret, &v);
    v.x = 0.0f; v.y = r[8]; v.z = 0.0f;
    *o2 = *sub_1405ab8a0(r, &ret, &v);
    v.x = 0.0f; v.y = 0.0f; v.z = r[9];
    *o3 = *sub_1405ab8a0(r, &ret, &v);
}
