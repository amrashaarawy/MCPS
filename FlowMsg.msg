// A flow = one elastic transfer. Created by a source, held by the server, deleted by the sink.
message FlowMsg {
    int classId;            
    double size;            // Mbit, fixed at creation
    double remaining;       // Mbit, drained by the server
    simtime_t arrivalTime;  // set by the source
}