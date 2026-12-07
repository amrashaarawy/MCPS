network MultiClassPS
{
    parameters:
        int numClasses = default(3);

       // @display("bgb=331,330");
    submodules:
        source[numClasses]: FlowSource {
            classId = index;
            //@display("p=80,126");
        }
        server: PSServer {
           // @display("p=119,46");
        }
        sink: FlowSink;
    connections:
        for i=0..sizeof(source)-1 {
            source[i].out --> server.in++;
        }
        server.out --> sink.in;
}
