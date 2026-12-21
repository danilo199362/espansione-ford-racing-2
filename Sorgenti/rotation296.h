// Plan by host seat and absolute exchange. Only two ghosts per driver
// are ever registered with the renderer or the race simulation.
typedef struct {
 DWORD pool[59],seed,deck[8][9];
 int n,count,seat,last;
 struct Load57 extra[11];
} Rotation296;
static Rotation296 rotation296;
static void candidates296(DWORD *pool,int n,int count,unsigned seat,DWORD state){
 Rotation296 *r=&rotation296;
 memset(r,0,sizeof *r);
 if(n<2||n>59||count<2||count>8||seat>=(unsigned)count)return;
 memcpy(r->pool,pool,n*sizeof *pool);
 r->seed=state;r->n=n;r->count=count;r->seat=seat;
}
static int index296(const DWORD *list,int size,DWORD car){
 for(int i=0;i<size;i++)if(list[i]==car)return i;
 return size;
}
typedef struct {
 DWORD models[11],order[11],mask[11];
 int owner[11],size;
} Draw296;
// Augment a matching within the current lap. A later driver may need
// an earlier driver's pick to keep both of their decks free of repeats.
static int match296(Draw296 *d,int k,unsigned *seen){
 for(int i=0;i<d->size;i++){
  int m=d->order[i];
  unsigned bit=1u<<m;
  if(!((d->mask[k]&~*seen)&bit))continue;
  *seen|=bit;
  if(d->owner[m]<0||match296(d,d->owner[m],seen)){
   d->owner[m]=k;return 1;
  }
 }
 return 0;
}
static int multi296(DWORD car){
 int i=variantId((void*)car);
 return i>=0&&count24(i)>1;
}
// Complete the driver/model graph to a regular bipartite graph. Each
// real seat needs every other model once. Dummy seats absorb the spare
// picks (including repeated starters). Removing a random perfect matching
// each lap leaves a regular graph, so no driver gets stuck on the last lap.
static int mixed985(Draw296 *d,DWORD sequence[8][9],int count,int last,DWORD *seed){
 int n=d->size,needed[11]={0};
 BYTE edges[11][11]={{0}};
 for(int m=0;m<n;m++){
  needed[m]=n-1;
  for(int k=0;k<count;k++)if(sequence[k][0]!=d->models[m]){
   edges[k][m]=1;needed[m]--;
  }
 }
 for(int k=count,m=0;k<n;k++)for(int a=1;a<n;a++){
  while(m<n&&!needed[m])m++;
  if(m>=n)return 0;
  edges[k][m]++;needed[m]--;
 }
 for(int b=1;b<=last;b++){
  for(int m=0;m<n;m++)d->owner[m]=-1;
  for(int k=0;k<n;k++){
   d->mask[k]=0;
   for(int m=0;m<n;m++)if(edges[k][m])d->mask[k]|=1u<<m;
   shuffle213(d->order,n,seed);
   unsigned seen=0;
   if(!match296(d,k,&seen))return 0;
  }
  for(int m=0;m<n;m++){
   int k=d->owner[m];
   edges[k][m]--;
   if(k<count)sequence[k][b]=d->models[m];
  }
 }
 return 1;
}
static int plan296(unsigned laps){
 Rotation296 *r=&rotation296;
 if(laps<2||r->count<2||!r->n)return 0;
 // Both physical holders must be initialized even for a two-lap race.
 int last=laps>9?8:laps==2?2:(int)laps-1;
 // The single-class Stock plan is already populated, including both holders.
 if(r->n==1){r->last=last;return 1;}
 DWORD seed=r->seed^0xad40bf31u,first[8]={0},seen[8]={0},sequence[8][9]={{0}};
 Draw296 d={0};
 int starts=0,extraPaint=0;
 for(int j=0;j<r->count;j++){
  int k=seat97(j,r->seat);
  if(k>=r->count||first[k]||!legs97(j)[0])return 0;
  first[k]=sequence[k][0]=legs97(j)[0];
 }
 for(int k=0;k<r->count;k++){
  if(index296(d.models,starts,first[k])==starts)d.models[starts++]=first[k];
 }
 // Reserve one additional bank per multi-paint imported replacement in
 // Same when possible. Native colours cost no additional body banks.
 shuffle213(r->pool,r->n,&seed);
 int budget=11;
 for(int a=0;a<starts;a++)if(multi296(d.models[a]))extraPaint++;
 if(extraPaint>11-starts)extraPaint=11-starts;
 int outside=0;
 for(int a=0;a<starts;a++){
  if(index296(r->pool,r->n,d.models[a])<r->n)d.models[d.size++]=d.models[a];
  else outside++;
 }
 // Keep two paint banks free in a nine-lap race. Shorter mixed
 // races need at most one more model than the number of drivers.
 int target=same292?last+starts:(last>=r->count?last:r->count)+1;
 if(target>budget-outside)target=budget-outside;
 for(int pass=0;pass<2;pass++)for(int i=0;i<r->n&&d.size<target;i++){
  DWORD car=r->pool[i];
  if(!car||index296(d.models,d.size,car)<d.size)continue;
  int paint=same292&&multi296(car);
  if(d.size+outside>=budget)break;
  if(!pass&&same292&&(d.size+outside+1+extraPaint+paint>budget||
     (paint&&extraPaint>=budget-(last+starts)&&last+starts<=budget)))continue;
  // When choices are scarce, finish the model deck before spending
  // the remaining banks on optional paint variants.
  d.models[d.size++]=car;
  if(!pass)extraPaint+=paint;
 }
 if(d.size<2)return 0;
 unsigned all=(1u<<d.size)-1;
 for(int m=0;m<d.size;m++)d.order[m]=m;
 for(int k=0;k<r->count;k++){
  int m=index296(d.models,d.size,first[k]);
  if(m<d.size)seen[k]=1u<<m;
 }
 if(same292)for(int k=1;k<r->count;k++)seen[0]|=seen[k];
 if(!same292&&!outside&&r->count<d.size&&last<d.size){
  if(!mixed985(&d,sequence,r->count,last,&seed))return 0;
 }else for(int b=1;b<=last;b++){
  shuffle213(d.order,d.size,&seed);
  int drivers=same292?1:r->count;
  for(int m=0;m<d.size;m++)d.owner[m]=-1;
  for(int k=0;k<drivers;k++){
   int prev=index296(d.models,d.size,sequence[k][b-1]);
   if((seen[k]&all)==all)seen[k]=0;
   d.mask[k]=all&~seen[k]&~(1u<<prev);
   if(!d.mask[k])d.mask[k]=all&~(1u<<prev);
   // At a deck boundary postpone the last three models, relaxing
   // oldest first only when the class is too small.
   for(int age=2;age<=3&&age<=b;age++){
    unsigned bit=1u<<index296(d.models,d.size,sequence[k][b-age]);
    if(d.mask[k]&~bit)d.mask[k]&=~bit;
   }
   unsigned visited=0;match296(&d,k,&visited);
  }
  int uses[11]={0};
  for(int m=0;m<d.size;m++)if(d.owner[m]>=0){
   sequence[d.owner[m]][b]=d.models[m];uses[m]++;
  }
  for(int k=0;k<drivers;k++){
   if(!sequence[k][b]){
    int best=-1;
    for(int i=0;i<d.size;i++){
     int m=d.order[i];
     if((d.mask[k]&(1u<<m))&&(best<0||uses[m]<uses[best]))best=m;
    }
    if(best<0)return 0;
    sequence[k][b]=d.models[best];uses[best]++;
   }
   seen[k]|=1u<<index296(d.models,d.size,sequence[k][b]);
  }
  if(same292)for(int k=1;k<r->count;k++)sequence[k][b]=sequence[0][b];
 }
 // Each additional body needs one node in both native asset lists.
 DWORD loaded[11];int size=0;
 for(int j=0;j<r->count;j++){
  int k=seat97(j,r->seat);
  memcpy(r->deck[j],sequence[k],sizeof r->deck[j]);
  for(int b=0;b<=2;b++){
   DWORD car=sequence[k][b];
   if(index296(loaded,size,car)==size)loaded[size++]=car;
   if(b)load57[j*2+b-1].car=legs97(j)[b]=car;
  }
 }
 DWORD tail=head57;int used=0;
 for(int b=3;b<=last;b++)for(int k=0;k<r->count;k++){
  DWORD car=sequence[k][b];
  if(index296(loaded,size,car)<size)continue;
  loaded[size++]=car;
  struct Load57 *link=r->extra+used++;
  link->car=car;link->node[3]=tail;tail=(DWORD)link;
 }
 load57[2*r->count-1].node[3]=tail;
 r->last=last;
 return 1;
}
