/* on9_cloak <0|1> : ON9 kök gizlemeyi (KSU feature on9_cloak) açar/kapatır.
 * root olarak çalışır (init servisi). KSU kontrol fd'sini sihirli reboot ile
 * alır, SET_FEATURE ioctl'si ile değeri yazar. Freestanding aarch64, libc yok. */
static long _sc(long n,long a,long b,long c,long d){
  register long x8 asm("x8")=n,x0 asm("x0")=a,x1 asm("x1")=b,x2 asm("x2")=c,x3 asm("x3")=d;
  asm volatile("svc #0":"+r"(x0):"r"(x8),"r"(x1),"r"(x2),"r"(x3):"memory","cc");
  return x0;
}
#define SYS_reboot 142
#define SYS_ioctl  29
#define SYS_write  64
#define SYS_exit   93
#define MAGIC1 0xDEADBEEFu
#define MAGIC2 0xCAFEBABEu
#define IOCTL_SET_FEATURE 0x40004B0Eu   /* _IOC(_IOC_WRITE,'K',14,0) */
#define FEATURE_ON9_CLOAK 10100u
struct setf { unsigned int feature_id; unsigned long long value; };
static void put(const char*s){long n=0;while(s[n])n++;_sc(SYS_write,2,(long)s,n,0);}
int cmain(long argc,char**argv){
  unsigned long long val=(argc>1&&argv[1]&&argv[1][0]=='1')?1:0;
  volatile int fd=-1;
  _sc(SYS_reboot,(long)MAGIC1,(long)MAGIC2,0,(long)&fd);
  if(fd<0){put("on9_cloak: KSU fd alinamadi\n");return 1;}
  struct setf c; c.feature_id=FEATURE_ON9_CLOAK; c.value=val;
  long r=_sc(SYS_ioctl,fd,(long)IOCTL_SET_FEATURE,(long)&c,0);
  if(r){put("on9_cloak: SET_FEATURE basarisiz\n");return 1;}
  put(val?"on9_cloak: acildi\n":"on9_cloak: kapatildi\n");
  return 0;
}
__attribute__((naked)) void _start(void){
  asm volatile("ldr x0,[sp]\n add x1,sp,#8\n bl cmain\n mov x8,#93\n svc #0\n");
}
