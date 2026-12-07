#include <omnetpp.h>
#include <vector>

using namespace omnetpp;

class FlowSink : public cSimpleModule
{
  private:
    std::vector<simsignal_t> sojournSignal;   // one per class
    std::vector<simsignal_t> sizeSignal;
    simtime_t warmup;

  protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
};
