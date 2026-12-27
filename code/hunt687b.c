// hunt687b: SA focused moves for Jacobsthal covering. usage k L sec seed out [initres]
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
static unsigned long long rngs;
static unsigned long long xr(void){rngs^=rngs<<13;rngs^=rngs>>7;rngs^=rngs<<17;return rngs;}
static int rnd(int n){return (int)(xr()%(unsigned)n);}
static double rndd(void){return (xr()>>11)*(1.0/9007199254740992.0);}
int K,L,*pr,*res,*cnt,*bres; int uncovered,best;
static void save(const char*out){FILE*f=fopen(out,"w");fprintf(f,"%d %d %d\n",K,L,best);
 for(int i=0;i<K;i++)fprintf(f,"%d %d\n",pr[i],bres[i]);fclose(f);}
int main(int argc,char**argv){
 if(argc<6)return 2; K=atoi(argv[1]);L=atoi(argv[2]);double secs=atof(argv[3]);
 rngs=strtoull(argv[4],0,10)|1; const char*out=argv[5];
 int cap=3000000;char*comp=calloc(cap,1);pr=malloc(K*4);int np=0;
 for(int i=2;np<K;i++)if(!comp[i]){pr[np++]=i;if(1LL*i*i<cap)for(long long j=1LL*i;j<cap;j+=i)comp[j]=1;}
 res=malloc(K*4);bres=malloc(K*4);cnt=calloc(L,4);
 struct timespec t0;clock_gettime(CLOCK_MONOTONIC,&t0);
 best=1<<30; long long steps=0; int epoch=0;
 while(1){
  struct timespec tn;clock_gettime(CLOCK_MONOTONIC,&tn);
  double el=(tn.tv_sec-t0.tv_sec)+(tn.tv_nsec-t0.tv_nsec)/1e9; if(el>secs||best==0)break;
  epoch++;
  // init / perturb best
  memset(cnt,0,L*4);
  if(epoch==1&&argc>6){FILE*f=fopen(argv[6],"r");int a,b,c;
    if(f){if(fscanf(f,"%d %d %d",&a,&b,&c)==3){for(int i=0;i<K;i++){int p,r;if(fscanf(f,"%d %d",&p,&r)==2)res[i]=((r%pr[i])+pr[i])%pr[i];}}fclose(f);}}
  else if(epoch>1&&best<1<<29&&rnd(4)!=0){
    memcpy(res,bres,K*4); int pert=1+rnd(K/5+2);
    for(int t=0;t<pert;t++){int i=rnd(K);res[i]=rnd(pr[i]);}
  } else {
    // greedy ascending with random tie noise, reserve last R
    for(int i=0;i<K;i++)res[i]=-1;
    int R=K/6; if(R<3)R=3;
    for(int i=0;i<K;i++){int p=pr[i];int br=rnd(p);long long bs=-1;
      if(i<K-R){for(int r=0;r<p;r++){long long s=0;for(int x=r;x<L;x+=p)if(cnt[x]==0)s++;
        s=s*64+rnd(63);if(s>bs){bs=s;br=r;}}}
      else{for(int r=0;r<p;r++){long long s=0;for(int x=r;x<L;x+=p)if(cnt[x]==0)s++;
        if(s>bs){bs=s;br=r;}}}
      res[i]=br;for(int x=br;x<L;x+=p)cnt[x]++;}
    // cnt rebuilt below anyway
    memset(cnt,0,L*4);
  }
  for(int i=0;i<K;i++)for(int x=res[i];x<L;x+=pr[i])cnt[x]++;
  uncovered=0;for(int x=0;x<L;x++)if(!cnt[x])uncovered++;
  double epoch_secs = secs/6.0; if(epoch_secs<5)epoch_secs=secs;
  double estart=el; long long estep=0;
  while(1){
    estep++;steps++;
    if((estep&16383)==0){struct timespec tn2;clock_gettime(CLOCK_MONOTONIC,&tn2);
      el=(tn2.tv_sec-t0.tv_sec)+(tn2.tv_nsec-t0.tv_nsec)/1e9;
      if(el>secs||el-estart>epoch_secs)break;}
    if(uncovered<best){best=uncovered;memcpy(bres,res,K*4);save(out);
      printf("t=%.1f epoch=%d uncovered=%d\n",el,epoch,best);fflush(stdout);
      if(best==0)break;}
    double frac=(el-estart)/epoch_secs; if(frac>1)frac=1;
    double T=1.5*pow(0.02/1.5,frac); // 1.5 -> 0.02
    int i; int s;
    if(rnd(100)<70){ // focused: uncovered x, random prime
      int x=-1;for(int t=0;t<100;t++){int c=rnd(L);if(!cnt[c]){x=c;break;}}
      if(x<0)continue;
      i=rnd(K); s=x%pr[i];
    }else{ i=rnd(K); s=rnd(pr[i]); }
    int p=pr[i],r=res[i]; if(s==r)continue;
    int loss=0,gain=0;
    for(int y=r;y<L;y+=p)if(cnt[y]==1)loss++;
    for(int y=s;y<L;y+=p)if(cnt[y]==0)gain++;
    int d=loss-gain;
    if(d<=0||rndd()<exp(-d/T)){
      for(int y=r;y<L;y+=p){cnt[y]--;if(!cnt[y])uncovered++;}
      for(int y=s;y<L;y+=p){if(!cnt[y])uncovered--;cnt[y]++;}
      res[i]=s;
    }
  }
 }
 printf("DONE k=%d L=%d best_uncovered=%d epochs=%d steps=%lld\n",K,L,best,epoch,steps);
 return best==0?0:1;
}
