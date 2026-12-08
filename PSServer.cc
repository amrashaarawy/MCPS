#include <string>
#include "PSServer.h"
#include "FlowMsg_m.h"

Define_Module(PSServer);

PSServer::~PSServer()
{
    for (FlowMsg *flow : flows)
        delete flow;
    cancelAndDelete(nextCompletion);
}

void PSServer::initialize()
{
    int K = gateSize("in");

    for (int k = 0; k < K; k++)
    {
        double c = par(("peakRate" + std::to_string(k)).c_str());
        peakRate.push_back(c);
        nPerClass.push_back(0);
        nSignal.push_back(registerSignal(("n" + std::to_string(k)).c_str()));
        shareSignal.push_back(registerSignal(("share" + std::to_string(k)).c_str()));
    }
    busySignal = registerSignal("busy");

    nextCompletion = new cMessage("nextCompletion");
    lastUpdate = simTime();

    emitStats();      // initial values
}

void PSServer::handleMessage(cMessage *msg)
{
    drain();

    if (msg == nextCompletion) {
        completeOne();
    }
    else {
        FlowMsg *flow = check_and_cast<FlowMsg *>(msg);
        flows.push_back(flow);
        nPerClass[flow->getClassId()]++;
    }

    replan();
    emitStats();
}

double PSServer::rate(int k, int n)
{
    return peakRate[k] / n;
}

void PSServer::drain()
{
    simtime_t now = simTime();
    double dt = (now - lastUpdate).dbl();
    int n = flows.size();

    for (FlowMsg *flow : flows)
        flow->setRemaining(flow->getRemaining() - rate(flow->getClassId(), n) * dt);

    lastUpdate = now;
}

void PSServer::completeOne()
{
    FlowMsg *flow = nextFlow;
    flows.remove(flow);
    nPerClass[flow->getClassId()]--;
    send(flow, "out");
}

void PSServer::replan()
{
    cancelEvent(nextCompletion);
    nextFlow = nullptr;

    int n = flows.size();
    if (n == 0)
        return;

    double tmin = 0;
    for (FlowMsg *flow : flows) {
        double t = flow->getRemaining() / rate(flow->getClassId(), n);
        if (nextFlow == nullptr || t < tmin) {
            tmin = t;
            nextFlow = flow;
        }
    }

    if (tmin < 0)
        tmin = 0;
    scheduleAt(simTime() + tmin, nextCompletion);
}

void PSServer::emitStats()
{
    int n = flows.size();

    for (int k = 0; k < (int)nPerClass.size(); k++) {
        emit(nSignal[k], nPerClass[k]);
        if (n > 0)
            emit(shareSignal[k], (double)nPerClass[k] / n);
        else
            emit(shareSignal[k], 0.0);
    }
    emit(busySignal, n > 0);
}





