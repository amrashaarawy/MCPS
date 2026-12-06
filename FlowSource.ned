simple FlowSource
{
	parameters:
		volatile double avgInterArrivalTime @unit(s);
		volatile double size;
		int classId;
      //@display("i=block/source");
    gates:
        output out;

}