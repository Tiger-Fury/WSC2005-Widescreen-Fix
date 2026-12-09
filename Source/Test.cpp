// Executes only our aspect updater against synthetic data, never game code.
#include "WSC2005Widescreen.cpp"
int main(){
 const size_t size=0x400000;
 BYTE* p=(BYTE*)VirtualAlloc(nullptr,size,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE);if(!p)return 1;
 const int modes[][2]={{800,600},{1280,720},{1600,900},{1920,1080},{2560,1440},{3840,2160},{3440,1440}};
 for(auto& mode:modes){
  memset(p,0,size);StoreFloat(p+0x3c75b0,1.0f);StoreFloat(p+0x3c799c,4.0f/3.0f);
  float factor=AspectFactor(float(mode[0]),float(mode[1]));
  if(!ApplyAspect(p,factor,1.0f)||fabsf(ReadFloat(p,0x3c799c)-float(mode[0])/mode[1])>0.00001f)return 2;
  for(size_t i=0;i<size;i++)if((i<0x3c75b0||i>=0x3c75b4)&&(i<0x3c799c||i>=0x3c79a0)&&p[i])return 3;
  if(!ApplyAspect(p,1.0f,factor)||fabsf(ReadFloat(p,0x3c799c)-4.0f/3.0f)>0.00001f)return 4;
  StoreFloat(p+0x3c75b0,2.0f);if(ApplyAspect(p,factor,1.0f))return 5;
 }
 memset(p,0,size);
 const BYTE aspect[]={0x0f,0x85,0xd1,0,0,0},width[]={0x3d,0x40,0x06,0,0},refresh[]={0x0f,0x87,0x8f,0,0,0};
 memcpy(p+0x344b,aspect,6);memcpy(p+0x345c,width,5);memcpy(p+0x348d,refresh,6);
 if(!InstallModePatches(p)||!InstallModePatches(p))return 6;
 if(p[0x344b]!=0x90||p[0x345d]!=0||p[0x345e]!=0x1e||p[0x348d]!=0x90)return 7;
 p[0x344c]=0xcc;if(InstallModePatches(p))return 8;
 const BYTE cd[]={0x81,0xec,0x08,0x04,0,0,0x53,0x55};memcpy(p+0x864b0,cd,8);
 if(InstallLocalDiscCheck(p,false)||memcmp(p+0x864b0,cd,8))return 9;
 if(!InstallLocalDiscCheck(p,true)||p[0x864b0]!=0xb8||p[0x864b5]!=0xc2||p[0x864b6]!=4)return 10;
 if(!InstallLocalDiscCheck(p,true))return 11;
 p[0x864b1]=0xcc;if(InstallLocalDiscCheck(p,true))return 12;
 VirtualFree(p,0,MEM_RELEASE);puts("PASS: seven aspect ratios, data bounds, 4:3 restoration, menu patches, repeat calls and altered-code rejection. Game not executed.");return 0;
}
