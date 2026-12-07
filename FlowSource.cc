#include "FlowSource.h"
#include "FlowMsg_m.h"

Define_Module(FlowSource);

FlowSource::~FlowSource()
{
    cancelAndDelete(nextArrival);
}

void FlowSource::initialize()
{
    classId = par("classId");
    nextArrival = new cMessage("nextArrival");

    double iat = par("avgInterArrivalTime");
    scheduleAt(simTime() + iat, nextArrival);
}

void FlowSource::handleMessage(cMessage *msg)
{
    double size = par("size");

    FlowMsg *flow = new FlowMsg("flow");
    flow->setClassId(classId);
    flow->setSize(size);
    flow->setRemaining(size);
    flow->setArrivalTime(simTime());

    send(flow, "out");

    double iat = par("avgInterArrivalTime");
    scheduleAt(simTime() + iat, nextArrival);
}
