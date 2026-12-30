#include "SessionTestCase.cpp"
#include <iostream>
using namespace SuiteSessionTests;
int main(){
 for(int end : {5,0,8}) {
  sparseResendFixture f;
  f.object->next(createLogon("ISLD","TW",1),UtcTimeStamp());
  f.object->setNextSenderMsgSeqNum(5);
  for(int i=5;i<=8;i++){
    FIX::Message order=createNewOrderSingle("ISLD","TW",i);
    order.setField(ClOrdID("LAB"+std::to_string(i)));
    if(!f.object->send(order)) return 1;
  }
  f.replies.clear();
  f.object->next(createResendRequest("ISLD","TW",2,2,end),UtcTimeStamp());
  std::cout<<"request 2.."<<end<<" sender="<<f.object->getExpectedSenderNum()<<"\n";
  for(auto& m:f.replies){
    for(int field:{35,34,43}) if(m.getHeader().isSetField(field)) std::cout<<field<<"="<<m.getHeader().getField(field)<<" ";
    for(int field:{123,36,11}) if(m.isSetField(field)) std::cout<<field<<"="<<m.getField(field)<<" ";
    std::cout<<"\n";
  }
 }
}
