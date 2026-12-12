
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int u, v, w;
} Edge;

int cmpEdge(const void* a, const void* b){
    Edge *x=(Edge*)a, *y=(Edge*)b;
    if(x->w != y->w) return x->w - y->w;
    if(x->u != y->u) return x->u - y->u;
    return x->v - y->v;
}

int find(int* parent, int x){
    if(parent[x]==x) return x;
    parent[x] = find(parent, parent[x]);
    return parent[x];
}
int unite(int* parent, int* rank, int a, int b){
    int ra=find(parent,a), rb=find(parent,b);
    if(ra==rb) return 0;
    if(rank[ra]<rank[rb]) parent[ra]=rb;
    else if(rank[rb]<rank[ra]) parent[rb]=ra;
    else { parent[rb]=ra; rank[ra]++; }
    return 1;
}

int main(){
    FILE *fin = fopen("input.txt","r");
    if(!fin){ fprintf(stderr,"Could not open input.txt\n"); return 1; }
    int n, m;
    if(fscanf(fin,"%d %d",&n,&m)!=2){ fprintf(stderr,"Bad header\n"); return 1; }
    Edge* edges = (Edge*)malloc(m*sizeof(Edge));
    for(int i=0;i<m;i++){
        fscanf(fin,"%d %d %d",&edges[i].u,&edges[i].v,&edges[i].w);
        if(edges[i].v < edges[i].u){ int t = edges[i].u; edges[i].u = edges[i].v; edges[i].v = t; } // normalize
    }
    fclose(fin);

    qsort(edges, m, sizeof(Edge), cmpEdge);

    int *parent = (int*)malloc(n*sizeof(int));
    int *rank = (int*)calloc(n,sizeof(int));
    for(int i=0;i<n;i++) parent[i]=i;

    Edge* mst = (Edge*)malloc((n-1)*sizeof(Edge));
    int cnt=0, cost=0;
    for(int i=0;i<m && cnt<n-1;i++){
        if(unite(parent, rank, edges[i].u, edges[i].v)){
            mst[cnt++] = edges[i];
            cost += edges[i].w;
        }
    }

    FILE *fout = fopen("output.txt","w");
    if(!fout){ fprintf(stderr,"Could not open output.txt\n"); return 1; }
    fprintf(fout,"Minimum cost: %d\n", cost);
    fprintf(fout,"Connections to establish:\n");

    // sort mst edges by (u,v)
    qsort(mst, cnt, sizeof(Edge), cmpEdge);
    for(int i=0;i<cnt;i++){
        fprintf(fout,"%d-%d\n", mst[i].u, mst[i].v);
    }
    fclose(fout);

    // clean up
    free(edges); free(parent); free(rank); free(mst);
    return 0;
}
