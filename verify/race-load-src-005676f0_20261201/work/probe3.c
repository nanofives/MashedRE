// FLAGS: /O2 /Ob1 /G5
#define AL(x) (((x) + 0xf) & ~0xf)
typedef struct { int f[8]; } S8;
int f_s8(int n, int m) { S8 s; s.f[0] = AL(n*4); s.f[1] = AL(n*4); s.f[2] = AL(n*4); s.f[3] = AL(m*4); s.f[4] = AL(n*4);
  s.f[5] = AL(m*8); s.f[6] = AL(n*4); s.f[7] = AL(m*4);
  return s.f[0] + s.f[1] + s.f[2] + s.f[3] + s.f[4] + s.f[5] + s.f[6] + s.f[7]; }
typedef struct { int a,b,c,d,e,f,g,h,i,j,k,l,m2,n2,o,p; } S16;
int f_s16(int n, int m) { S16 s; s.a=AL(n*4); s.b=AL(n*4); s.c=AL(n*4); s.d=AL(m*4); s.e=AL(n*4); s.f=AL(m*8); s.g=AL(n*4); s.h=AL(m*4);
  s.i=AL(n*4); s.j=AL(n*4); s.k=AL(n*4); s.l=AL(m*4); s.m2=AL(n*4); s.n2=AL(m*8); s.o=AL(n*4); s.p=AL(m*4);
  return s.a+s.b+s.c+s.d+s.e+s.f+s.g+s.h+s.i+s.j+s.k+s.l+s.m2+s.n2+s.o+s.p; }
int f_blk(int n, int m) { int t = 0; { int s = AL(n*4); t += s; } { int s = AL(n*4); t += s; } { int s = AL(m*4); t += s; } { int s = AL(n*4); t += s; } return t; }
int f_pp(int n, int m, int *out) { int t; int s0, s1, s2, s3; s0 = AL(n*4); s1 = AL(n*4); s2 = AL(m*4); s3 = AL(n*4); out[0] = s0; t = s0 + s1 + s2 + s3; return t; }
