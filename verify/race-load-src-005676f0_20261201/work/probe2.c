// FLAGS: /O2 /Ob1 /G5
#define AL(x) (((x) + 0xf) & ~0xf)
int f_arr(int n, int m) { int s[6]; s[0] = AL(n*4); s[1] = AL(n*4); s[2] = AL(n*4); s[3] = AL(m*4); s[4] = AL(n*4); s[5] = AL(n*4);
  return s[0] + s[1] + s[2] + s[3] + s[4] + s[5]; }
typedef struct { int a, b, c, d, e; } S;
int f_struct(int n, int m) { S s; s.a = AL(n*4); s.b = AL(n*4); s.c = AL(n*4); s.d = AL(m*4); s.e = AL(n*4);
  return s.a + s.b + s.c + s.d + s.e; }
static __inline int Sz(int n) { return AL(n * 4); }
int f_inl(int n, int m) { return Sz(n) + Sz(n) + Sz(n) + Sz(m) + Sz(n); }
int f_vars(int n, int m) { int a = AL(n*4), b = AL(n*4), c = AL(n*4), d = AL(m*4), e = AL(n*4); return a + b + c + d + e; }
