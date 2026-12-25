#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
static unsigned long long s;
static unsigned rnd(){s^=s<<13;s^=s>>7;s^=s<<17;return (unsigned)(s>>32);}
int N;char *inA,*bestA;int *r;int *alist;int na;long nodes,budget;int maxdepth;double Wprior,Wnoise;
double fpen(int x){static double f[]={6,1,0,0,0,0,0.5,3,12,100};return x<10?f[x]:100+50*(x-9);}
int include_ok(int x){if(r[x]+2>8)return 0;for(int i=0;i<na;i++){int sm=x+alist[i];if(sm<=N&&r[sm]+2>8)return 0;}if(2*x<=N&&r[2*x]+1>8)return 0;return 1;}
void do_include(int x){inA[x]=1;for(int i=0;i<na;i++){int sm=x+alist[i];if(sm<=N)r[sm]+=2;}if(2*x<=N)r[2*x]+=1;alist[na++]=x;}
void undo_include(int x){na--;for(int i=0;i<na;i++){int sm=x+alist[i];if(sm<=N)r[sm]-=2;}if(2*x<=N)r[2*x]-=1;inA[x]=0;}
int dfs(int x){
 if(x>maxdepth){maxdepth=x;memcpy(bestA,inA,N+1);}
 if(x>N)return 1;
 if(++nodes>budget)return -1;
 int canout=(r[x]>=1&&r[x]<=8);
 int canin=include_ok(x);
 if(!canout&&!canin)return 0;
 int firstin;
 if(canout&&canin){
  double delta=0;
  for(int i=0;i<na;i++){int sm=x+alist[i];if(sm<=N&&sm>x)delta+=fpen(r[sm]+2)-fpen(r[sm]);}
  if(2*x<=N)delta+=fpen(r[2*x]+1)-fpen(r[2*x]);
  double p=1.18/sqrt(x+1.0);if(p>0.9)p=0.9;
  delta-=Wprior*log(p/(1-p));
  double noise=Wnoise*((rnd()/(double)4294967296.0)-0.5);
  firstin=(delta+noise<0);
 }else firstin=canin;
 for(int t=0;t<2;t++){int goin=(t==0)?firstin:!firstin;
  if(goin&&!canin)continue;if(!goin&&!canout)continue;
  if(goin)do_include(x);
  int res=dfs(x+1);
  if(goin)undo_include(x);
  if(res!=0)return res;
 }
 return 0;
}
int main(int argc,char**argv){N=atoi(argv[1]);budget=atol(argv[2]);s=strtoull(argv[3],0,10);Wprior=atof(argv[4]);Wnoise=atof(argv[5]);
 inA=calloc(N+1,1);bestA=calloc(N+1,1);r=calloc(N+1,sizeof(int));alist=malloc(sizeof(int)*(N+1));na=0;nodes=0;maxdepth=0;
 do_include(0);do_include(1);
 int res=dfs(2);
 int lim=(res==1?N:maxdepth-1);
 memset(r,0,sizeof(int)*(N+1));int cnt=0;for(int x=0;x<=lim;x++)if(bestA[x])cnt++;
 for(int a=0;a<=lim;a++)if(bestA[a])for(int b=0;b<=lim;b++)if(bestA[b]&&a+b<=lim)r[a+b]++;
 int good=0;while(good<=lim&&r[good]>=1&&r[good]<=8)good++;good--;
 printf("res=%d maxdepth=%d nodes=%ld lim=%d na=%d goodprefix=%d\n",res,maxdepth,nodes,lim,cnt,good);
 printf("A=");for(int x=0;x<=lim;x++)if(bestA[x])printf("%d,",x);printf("\n");
 return 0;}
