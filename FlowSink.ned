simple FlowSink
{
    parameters:
       // @display("i=block/sink");

        @signal[sojourn0](type="simtime_t");
        @signal[sojourn1](type="simtime_t");
        @signal[sojourn2](type="simtime_t");
        @signal[size0](type="double");
        @signal[size1](type="double");
        @signal[size2](type="double");

        @statistic[sojourn0](title="sojourn time, class 0"; unit=s; record=vector?,mean,sum,count; interpolationmode=none);
        @statistic[sojourn1](title="sojourn time, class 1"; unit=s; record=vector?,mean,sum,count; interpolationmode=none);
        @statistic[sojourn2](title="sojourn time, class 2"; unit=s; record=vector?,mean,sum,count; interpolationmode=none);
        @statistic[size0](title="flow size, class 0"; record=sum,mean; interpolationmode=none);
        @statistic[size1](title="flow size, class 1"; record=sum,mean; interpolationmode=none);
        @statistic[size2](title="flow size, class 2"; record=sum,mean; interpolationmode=none);

    gates:
        input in;
}