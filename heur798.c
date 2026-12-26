#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
// usage: heur798 m t seconds seed
int m,t;
int uncovered(int *pts){ // pts: t point indices, x=p/m y=p%m
  static unsigned char cov[10000];
  memset(cov,0,m*m);
  for(int i=0;i<t;i++)for(int j=i+1;j<t;j++){
    int x1=pts[i]/m,y1=pts[i]%m,x2=pts[j]/m,y2=pts[j]%m;
    int dx=x2-x1,dy=y2-y1;
    for(int x=0;x<m;x++)for(int y=0;y<m;y++)
      if((x-x1)*dy==(y-y1)*dx) cov[x*m+y]=1;
  }
  int u=0; for(int i=0;i<m*m;i++) if(!cov[i])u++;
  return u;
}
int main(int argc,char**argv){
  m=atoi(argv[1]);t=atoi(argv[2]);double secs=atof(argv[3]);
  srand(atoi(argv[4]));
  int *pts=malloc(t*sizeof(int)),*best=malloc(t*sizeof(int));
  int bestu=1e9;
  clock_t start=clock();
  long iter=0;
  while((double)(clock()-start)/CLOCKS_PER_SEC<secs){
    // random restart
    for(int i=0;i<t;i++){int p,dup;do{p=rand()%(m*m);dup=0;for(int j=0;j<i;j++)if(pts[j]==p)dup=1;}while(dup);pts[i]=p;}
    int cur=uncovered(pts);
    double T0=2.0;
    for(int step=0;step<20000 && cur>0;step++){
      double frac=step/20000.0;
      double T=T0*(1-frac)+0.01;
      int i=rand()%t, old=pts[i], np;
      do{np=rand()%(m*m);}while(0);
      int dup=0;for(int j=0;j<t;j++)if(j!=i&&pts[j]==np)dup=1;
      if(dup)continue;
      pts[i]=np;int nu=uncovered(pts);iter++;
      if(nu<=cur || (rand()/(double)RAND_MAX)<exp(-(nu-cur)/T)) cur=nu;
      else pts[i]=old;
      if(cur<bestu){bestu=cur;memcpy(best,pts,t*sizeof(int));
        printf("m=%d t=%d uncovered=%d pts:",m,t,bestu);
        for(int j=0;j<t;j++)printf(" (%d,%d)",best[j]/m,best[j]%m);
        printf("\n");fflush(stdout);
        if(bestu==0)return 0;
      }
    }
  }
  printf("DONE m=%d t=%d best_uncovered=%d iter=%ld\n",m,t,bestu,iter);
  return 0;
}
