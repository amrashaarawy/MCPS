network MultiClassPS
{
    parameters:
        int numClasses = default(3);

        submodules:
        source[numClasses]: FlowSource {
            classId = index;
        }
        server: PSServer;
        sink: FlowSink;

    connections:
        for i=0..sizeof(source)-1 {
            source[i].out --> server.in++;
        }
        server.out --> sink.in;
}
