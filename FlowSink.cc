#include "FlowSink.h"
#include "FlowMsg_m.h"

Define_Module(FlowSink);

void FlowSink::initialize()
{
    int K = getParentModule()->par("numClasses");

    for (int k = 0; k < K; k++) {
        sojournSignal.push_back(registerSignal(("sojourn" + std::to_string(k)).c_str()));
        sizeSignal.push_back(registerSignal(("size" + std::to_string(k)).c_str()));
    }

    warmup = getSimulation()->getWarmupPeriod();
}

void FlowSink::handleMessage(cMessage *msg)
{
    FlowMsg *flow = check_and_cast<FlowMsg *>(msg);

    if (flow->getArrivalTime() >= warmup) {
        int k = flow->getClassId();
        emit(sojournSignal[k], simTime() - flow->getArrivalTime());
        emit(sizeSignal[k], flow->getSize());
    }

    delete flow;
}
