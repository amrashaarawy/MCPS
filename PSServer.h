#include <omnetpp.h>
#include <vector>
#include <list>
#include "FlowMsg_m.h"

using namespace omnetpp;

class PSServer : public cSimpleModule
{
    private:
        // state
        std::list<FlowMsg *> flows;
        cMessage *nextCompletion = nullptr;  // self msg
        simtime_t lastUpdate = 0;
        std::vector<int> nPerClass;
        std::vector<double> peakRate;
        FlowMsg *nextFlow = nullptr;         // the flow nextCompletion refers to

        // signals
        std::vector<simsignal_t> nSignal;
        std::vector<simsignal_t> shareSignal;
        simsignal_t busySignal;

        double rate(int k, int n);

        void drain();
        void completeOne();
        void replan();
        void emitStats();

    public:
        virtual ~PSServer();

    protected:
        virtual void initialize() override;
        virtual void handleMessage(cMessage *msg) override;
};
