#define FLOWSOURCE_H_

#include <omnetpp.h>

using namespace omnetpp;

class FlowSource : public cSimpleModule
{
  private:
    cMessage *nextArrival = nullptr;   // the one reusable self-message
    int classId = 0;                   // read once from the NED parameter

  public:
    virtual ~FlowSource();

  protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
};
