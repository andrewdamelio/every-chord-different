/*
 * kchord_search.c
 *
 * a_k(n) = smallest m such that some n-element subset of Z/mZ has all of its
 * k-element subsets pairwise inequivalent under translation (k = 3 or 4).
 * Music: fewest equal divisions of the octave allowing an n-note scale in
 * which no k-note chord is a transposition of another.
 *
 * a_4(4..12) = 4, 8, 11, 15, 20, 24, 32, 40, 48
 * a_3(3..13) = 3, 6, 11, 18, 24, 30, 37, 48, 60, 74, 84 (see also triad_unique_search.c)
 *
 * Author: Andrew D'Amelio, Dec 2026
 *
 * Build:  gcc -O3 -o kchord_search kchord_search.c
 * Usage:  ./kchord_search k n m_min m_max
 *         e.g. ./kchord_search 4 10 4 40   ->  ... m=32 FOUND
 *
 * Exhaustive depth-first search with the same reductions as
 * triad_unique_search.c (smallest gap first, reflection, forward checking).
 * Each k-chord class is stored as the least rotation of its cyclic gap
 * sequence. A "none" line proves no valid set exists for that m.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int m,N,K,s[64],k; static unsigned char *used; static int *stamp,st; static long long nodes;
static int canon(int *v,int r){ // v sorted, r elements; canonical rotation of gaps -> int
 int g[8]; for(int i=0;i<r;i++) g[i]=(i<r-1? v[i+1]-v[i] : m-v[r-1]+v[0]);
 int best=-1;
 for(int s0=0;s0<r;s0++){int code=0; for(int i=0;i<r-1;i++) code=code*m+g[(s0+i)%r]; if(best<0||code<best) best=code;}
 return best;}
// enumerate (K-1)-subsets of s[0..k-1] combined with y; check/mark
static int sub[8];
static int walk(int start,int depth,int y,int mode,int *buf,int *nb){
 if(depth==K-1){int v[8]; for(int i=0;i<K-1;i++) v[i]=sub[i]; v[K-1]=y; // y is max
   int c=canon(v,K);
   if(mode==0){ if(used[c]||stamp[c]==st) return 0; stamp[c]=st; return 1;}
   used[c]=1; buf[(*nb)++]=c; return 1;}
 for(int i=start;i<k;i++){sub[depth]=s[i]; if(!walk(i+1,depth+1,y,mode,buf,nb)) return 0;}
 return 1;}
static int compat(int y){st++; return walk(0,0,y,0,0,0);}
static int rec(int *cand,int nc){
 nodes++; if(k==N) return 1; int need=N-k; if(nc<need) return 0;
 int g=s[1], hi=(k>=3)? m-(s[2]-s[1]) : m-g;
 int *buf=malloc(sizeof(int)*20000), *nx=malloc(sizeof(int)*(nc+1));
 for(int ci=0;ci<nc;ci++){int x=cand[ci]; if(nc-ci<need||x>hi) break;
   int nb=0; walk(0,0,x,1,buf,&nb); s[k++]=x;
   if(need==1){free(buf);free(nx);return 1;}
   int hi2=(k>=3)? m-(s[2]-s[1]) : m-g, nn=0;
   for(int cj=ci+1;cj<nc;cj++){int y=cand[cj]; if(y-x<g) continue; if(y>hi2) break; if(compat(y)) nx[nn++]=y;}
   if(nn>=need-1 && rec(nx,nn)){free(buf);free(nx);return 1;}
   k--; for(int t=0;t<nb;t++) used[buf[t]]=0;}
 free(buf);free(nx);return 0;}
int main(int argc,char**argv){
 if(argc!=5){fprintf(stderr,"usage: %s k n m_min m_max\n",argv[0]);return 1;}
 if(atoi(argv[1])<3||atoi(argv[1])>4){fprintf(stderr,"k must be 3 or 4\n");return 1;}
K=atoi(argv[1]);N=atoi(argv[2]);int m0=atoi(argv[3]),m1=atoi(argv[4]);
 for(m=m0;m<=m1;m++){long sz=1;for(int i=0;i<K-1;i++) sz*=m; used=calloc(sz,1); stamp=calloc(sz,sizeof(int)); st=0;
  int found=0; nodes=0;
  for(int g=1;g*N<=m&&!found;g++){memset(used,0,sz); s[0]=0;s[1]=g;k=2;
   int cand[400],nc=0; for(int y=2*g;y<=m-g;y++){ if(k<K-1){cand[nc++]=y;continue;} if(compat(y)) cand[nc++]=y;}
   if(rec(cand,nc)) found=1;}
  printf("k=%d n=%d m=%d %s nodes=%lld",K,N,m,found?"FOUND":"none",nodes); if(found){printf(" :");for(int i=0;i<N;i++)printf(" %d",s[i]);} printf("\n"); fflush(stdout);
  free(used);free(stamp); if(found) break;}}
