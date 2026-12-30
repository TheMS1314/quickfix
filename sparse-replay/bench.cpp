#include <config.h>
#include <FileStore.h>
#include <chrono>
#include <random>
#include <iostream>
#include <stdexcept>
using namespace FIX;
using namespace std;
SessionID id(const char* sender) { return SessionID(BeginString("FIX.4.2"),SenderCompID(sender),TargetCompID("LAB")); }
int main(){
  MemoryStore mem;
  map<int,string> reference;
  mt19937 rand(713);
  {
    FileStore disk("store",id("CHECK"));
    disk.reset();
    for(int i=0;i<180;i++){
      int k=1+rand()%512;
      string value=to_string(i);
      mem.set(k,value); disk.set(k,value); reference[k]=value;
    }
  }
  FileStore disk("store",id("CHECK"));
  vector<string> a,b,expected;
  int missing=0, wrong=0;
  for(int i=0;i<5000;i++){
    int lo=1+rand()%530, hi=lo+int(rand()%106)-5;
    expected.clear();
    for(auto& kv:reference) if(kv.first>=lo && kv.first<=hi) expected.push_back(kv.second);
    mem.get(lo,hi,a); disk.get(lo,hi,b);
    if(a!=expected) missing++;
    if(b!=expected) wrong++;
  }
  cout<<"oracle,"<<missing<<","<<wrong<<"\n";
  if(wrong) return 1;
  for(int stride:{1,100,1000,10000,0}){
    string key="STEP"+to_string(stride);
    FileStore file("store",id(key.c_str()));
    file.reset();
    expected.clear();
    for(int i=1;i<=1000;i++){
      string msg=to_string(i)+string(192,'x');
      file.set(stride ? i*stride : 1000000+i,msg); expected.push_back(msg);
    }
    file.refresh();
    int end=stride?stride*1000:1001000;
    file.get(1,end,b);
    if(b!=expected) return 2;
    int reps=stride==1?80:stride==100?30:stride==10000?3:8;
    auto start=chrono::steady_clock::now();
    for(int i=0;i<reps;i++) file.get(1,end,b);
    double us=chrono::duration<double,micro>(chrono::steady_clock::now()-start).count()/reps;
    if(b!=expected) return 3;
    cout<<"time,"<<end<<","<<us<<"\n";
  }
}
