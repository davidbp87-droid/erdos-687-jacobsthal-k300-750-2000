// hunt687c: weighted SA (PAWS weights) for Jacobsthal covering. usage k L sec seed out [init]
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
static unsigned long long rngs;
static unsigned long long xr(void){rngs^=rngs<<13;rngs^=rngs>>7;rngs^=rngs<<17;return rngs;}
static int rnd(int n){return (int)(xr()%(unsigned)n);}
static double rndd(void){return (xr()>>11)*(1.0/9007199254740992.0);}
int K,L,*pr,*res,*cnt,*bres,*wgt; int uncovered,best; long long wunc;
static void save(const char*out){FILE*f=fopen(out,"w");fprintf(f,"%d %d %d\n",K,L,best);
 for(int i=0;i<K;i++)fprintf(f,"%d %d\n",pr[i],bres[i]);fclose(f);}
static double now(struct timespec*t0){struct timespec tn;clock_gettime(CLOCK_MONOTONIC,&tn);
 return (tn.tv_sec-t0->tv_sec)+(tn.tv_nsec-t0->tv_nsec)/1e9;}
int main(int argc,char**argv){
 if(argc<6)return 2; K=atoi(argv[1]);L=atoi(argv[2]);double secs=atof(argv[3]);
 rngs=strtoull(argv[4],0,10)|1; const char*out=argv[5];
 int cap=3000000;char*comp=calloc(cap,1);pr=malloc(K*4);int np=0;
 for(int i=2;np<K;i++)if(!comp[i]){pr[np++]=i;if(1LL*i*i<cap)for(long long j=1LL*i;j<cap;j+=i)comp[j]=1;}
 res=malloc(K*4);bres=malloc(K*4);cnt=calloc(L,4);wgt=malloc(L*4);
 struct timespec t0;clock_gettime(CLOCK_MONOTONIC,&t0);
 best=1<<30; long long steps=0; int epoch=0; double el=0;
 while(el<secs&&best>0){
  epoch++;
  memset(cnt,0,L*4); for(int x=0;x<L;x++)wgt[x]=1;
  if(epoch==1&&argc>6){FILE*f=fopen(argv[6],"r");int a,b,c;
    if(f&&fscanf(f,"%d %d %d",&a,&b,&c)==3){for(int i=0;i<K;i++){int p,r;if(fscanf(f,"%d %d",&p,&r)==2)res[i]=((r%pr[i])+pr[i])%pr[i];else res[i]=0;}}
    if(f)fclose(f);}
  else if(epoch>1&&best<1<<29&&rnd(5)!=0){
    memcpy(res,bres,K*4); int pert=2+rnd(7);
    for(int t=0;t<pert;t++){int i=rnd(K);res[i]=rnd(pr[i]);}
  } else {
    int R=K/6; if(R<3)R=3;
    for(int i=0;i<K;i++){int p=pr[i];int br=rnd(p);long long bs=-1;
      for(int r=0;r<p;r++){long long s=0;for(int x=r;x<L;x+=p)if(cnt[x]==0)s++;
        if(i<K-R)s=s*64+rnd(63); if(s>bs){bs=s;br=r;}}
      res[i]=br;for(int x=br;x<L;x+=p)cnt[x]++;}
    memset(cnt,0,L*4);
  }
  for(int i=0;i<K;i++)for(int x=res[i];x<L;x+=pr[i])cnt[x]++;
  uncovered=0;wunc=0;for(int x=0;x<L;x++)if(!cnt[x]){uncovered++;wunc+=wgt[x];}
  double epoch_secs=secs/4.0; double estart=el; long long estep=0,since_best=0;
  int epoch_best=uncovered;
  while(1){
    estep++;steps++;since_best++;
    if((estep&16383)==0){el=now(&t0); if(el>secs||el-estart>epoch_secs)break;}
    if(uncovered<best){best=uncovered;memcpy(bres,res,K*4);save(out);since_best=0;
      printf("t=%.1f epoch=%d uncovered=%d\n",el,epoch,best);fflush(stdout);
      if(best==0)break;}
    if(uncovered<epoch_best){epoch_best=uncovered;since_best=0;}
    if(since_best>250000){since_best=0;
      for(int x=0;x<L;x++)if(!cnt[x]){if(wgt[x]<50){wgt[x]++;wunc++;}}
      if(rnd(3)==0){wunc=0;for(int x=0;x<L;x++){wgt[x]=(wgt[x]+1)/2;if(!cnt[x])wunc+=wgt[x];}}
    }
    double frac=(el-estart)/epoch_secs; if(frac>1)frac=1;
    double T=0.7*pow(0.01/0.7,frac);
    int i,s;
    if(rnd(2000)==0){ // best residue for a random prime (weighted)
      i=rnd(K);int p=pr[i],r=res[i];
      // gain[r] weighted holes in class, loss only for current r
      long long loss=0;for(int y=r;y<L;y+=p)if(cnt[y]==1)loss+=wgt[y];
      long long bg=-1; s=r;
      for(int rr=0;rr<p;rr++){long long g=0;for(int y=rr;y<L;y+=p)if(!cnt[y])g+=wgt[y];
        if(g>bg){bg=g;s=rr;}}
      if(s==r)continue;
      long long d=loss-bg;
      if(d>0&&rndd()>=exp(-d/T))continue;
    } else if(rnd(100)<85){
      int x=-1;for(int t=0;t<100;t++){int c=rnd(L);if(!cnt[c]){x=c;break;}}
      if(x<0)continue;
      i=rnd(K); s=x%pr[i];
      int p=pr[i],r=res[i]; if(s==r)continue;
      long long loss=0,gain=0;
      for(int y=r;y<L;y+=p)if(cnt[y]==1)loss+=wgt[y];
      for(int y=s;y<L;y+=p)if(!cnt[y])gain+=wgt[y];
      long long d=loss-gain;
      if(d>0&&rndd()>=exp(-d/T))continue;
    } else { i=rnd(K); s=rnd(pr[i]);
      int p=pr[i],r=res[i]; if(s==r)continue;
      long long loss=0,gain=0;
      for(int y=r;y<L;y+=p)if(cnt[y]==1)loss+=wgt[y];
      for(int y=s;y<L;y+=p)if(!cnt[y])gain+=wgt[y];
      long long d=loss-gain;
      if(d>0&&rndd()>=exp(-d/T))continue;
    }
    int p=pr[i],r=res[i]; if(s==r)continue;
    for(int y=r;y<L;y+=p){cnt[y]--;if(!cnt[y]){uncovered++;wunc+=wgt[y];}}
    for(int y=s;y<L;y+=p){if(!cnt[y]){uncovered--;wunc-=wgt[y];}cnt[y]++;}
    res[i]=s;
  }
  el=now(&t0);
 }
 printf("DONE k=%d L=%d best_uncovered=%d epochs=%d steps=%lld\n",K,L,best,epoch,steps);
 return best==0?0:1;
}
