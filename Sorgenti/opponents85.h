/* PC 2004: only the mixed opponents branch of 470150 reaches this hook.
   Both the native candidate and usage arrays hold 20 DWORDs. Keep FR2's
   own random draw, player exclusion, repeat limit, slot and paint logic. */
static int opponents85(BYTE *frame,DWORD ctx,DWORD online){
 if(!frame||online||!ctx||U(ctx)!=5||U(ctx+0x58)>1||U(ctx+0xb80)==3)return 0;
 DWORD group=U(frame-0x3c),player=U(frame-0x34),db=U(frame-0x48);
 if(group<1||group>4||!player||group!=groupGallery||vintageGallery||
    !db||db!=U(0x52f8b8)||U(db+4)!=35)return 0;
 // Rebuild the full list even if TAB currently shows only imports.
 DWORD pool[20],q=U(db+8);
 int n=0,index=-1;
 for(int i=0;i<35;i++,q=U(q+12)){
  if(!q||U(q)!=(DWORD)i)return 0;
  DWORD d=(q+31)&~15u;
  if(U(d+0x140)!=group)continue;
  if(n>=20)return 0;
  if(d==player)index=n;
  pool[n++]=d;
 }
 int stock=n;
 if(q||!stock)return 0;
 for(unsigned i=0;i<24;i++){
  if(specs[i].category!=group||!(ready27&(1u<<i)))continue;
  DWORD d=(DWORD)variants[i].car;
  if(U(d+0x140)!=group||!U(d+0x174)||!U(d+0x188))continue;
  if(n>=20)return 0;
  if(d==player)index=n;
  pool[n++]=d;
 }
 if(index<0||n==stock)return 0;
 memcpy(frame-0x98,pool,n*sizeof(DWORD));
 U(frame-0x30)=index;
 if(diagnostics82){
  char msg[100];
  snprintf(msg,sizeof msg,"Solo AI class=%lu pool=%d stock=%d FR3=%d player=%d",group,n,stock,n-stock,index);
  report(msg);
 }
 return n;
}
