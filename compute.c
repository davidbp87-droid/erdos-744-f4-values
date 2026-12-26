/* Exact f_4(n) for n<=8 by exhaustive labelled enumeration (Erdos #744).
   f_4(n): min m such that some n-vertex 4-critical graph (chi=4, every
   proper subgraph 3-colourable) becomes bipartite after deleting m edges.
   For each labelled graph: min degree>=3 (necessary for 4-critical),
   not 3-colourable, every edge-deletion 3-colourable (with min degree>=1
   this implies every proper subgraph is 3-colourable: a proper subgraph
   missing a vertex v is contained in G-e for e incident to v; a proper
   spanning subgraph misses an edge), and bipartite-deletion number =
   min over bipartitions of within-part edges.  Reports min m and a witness,
   or NONE if no 4-critical graph exists. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int n, m, U[28], V[28];
static int adj[8];
static int colourable3(int adjm[8], int skip_e) {
    /* backtracking 3-colouring; skip_e = edge index to omit, or -1 */
    int col[8]; for (int i=0;i<n;i++) col[i]=-1;
    int order[8]; for (int i=0;i<n;i++) order[i]=i;
    /* simple degree order */
    for (int i=0;i<n;i++) for (int j=i+1;j<n;j++) {
        int di=__builtin_popcount(adjm[order[i]]), dj=__builtin_popcount(adjm[order[j]]);
        if (dj>di){int t=order[i];order[i]=order[j];order[j]=t;}
    }
    int idx=0; int nextc[8]={0};
    while (idx>=0) {
        if (idx==n) return 1;
        int v=order[idx]; int placed=0;
        while (nextc[idx]<3) {
            int c=nextc[idx]++; int ok=1;
            for (int w=0;w<n;w++) if (col[w]==c && (adjm[v]>>w&1)) {
                if (skip_e>=0 && ((U[skip_e]==v&&V[skip_e]==w)||(U[skip_e]==w&&V[skip_e]==v))) continue;
                ok=0; break;
            }
            if (ok){col[v]=c; placed=1; break;}
        }
        if (placed){idx++; if(idx<n) nextc[idx]=0;}
        else {col[v]=-1; idx--;}
    }
    return 0;
}
int main(int argc,char**argv){
    n=atoi(argv[1]); m=0;
    for(int i=0;i<n;i++)for(int j=i+1;j<n;j++){U[m]=i;V[m]=j;m++;}
    long long total=1LL<<m; int best=99; long long bestmask=-1; long long crit=0;
    #pragma omp parallel
    {
    int adjl[8];
    #pragma omp for schedule(dynamic, 1<<16)
    for(long long mask=0;mask<total;mask++){
        int deg[8]={0}; int ecount=__builtin_popcountll(mask);
        if (2*ecount < 3*n) continue; /* min degree>=3 */
        for(int e=0;e<m;e++) if(mask>>e&1){deg[U[e]]++;deg[V[e]]++;}
        int ok=1; for(int i=0;i<n;i++) if(deg[i]<3) ok=0;
        if(!ok) continue;
        for(int i=0;i<n;i++) adjl[i]=0;
        for(int e=0;e<m;e++) if(mask>>e&1){adjl[U[e]]|=1<<V[e];adjl[V[e]]|=1<<U[e];}
        if (colourable3(adjl,-1)) continue;
        for(int e=0;e<m && ok;e++) if(mask>>e&1)
            if(!colourable3(adjl,e)) ok=0;
        if(!ok) continue;
        int del=99;
        for(int part=0;part<(1<<n);part++){
            int within=0;
            for(int e=0;e<m;e++) if(mask>>e&1)
                if( ((part>>U[e])&1)==((part>>V[e])&1) ) within++;
            if(within<del) del=within;
        }
        #pragma omp critical
        { crit++; if(del<best){best=del;bestmask=mask;} }
    }
    }
    if(bestmask<0){printf("n=%d NO 4-critical graph\n",n);return 0;}
    printf("n=%d f_4(n)=%d  4-critical labelled graphs=%lld  witness edges:",n,best,crit);
    for(int e=0;e<m;e++) if(bestmask>>e&1) printf(" (%d,%d)",U[e],V[e]);
    printf("\n"); return 0;
}
