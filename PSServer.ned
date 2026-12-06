simple PSServer
{
    parameters:
        double peakRate0;    // Mbit/s
        double peakRate1;
        double peakRate2;
        //@display("i=block/server");

        @signal[n0](type="long");
        @signal[n1](type="long");
        @signal[n2](type="long");
        @signal[busy](type="bool");
        @signal[share0](type="double");
        @signal[share1](type="double");
        @signal[share2](type="double");

        @statistic[n0](title="active flows, class 0"; record=vector?,timeavg; interpolationmode=sample-hold);
        @statistic[n1](title="active flows, class 1"; record=vector?,timeavg; interpolationmode=sample-hold);
        @statistic[n2](title="active flows, class 2"; record=vector?,timeavg; interpolationmode=sample-hold);
        @statistic[busy](title="server busy state"; record=vector?,timeavg; interpolationmode=sample-hold);
        @statistic[share0](title="resource share, class 0"; record=vector?,timeavg; interpolationmode=sample-hold);
        @statistic[share1](title="resource share, class 1"; record=vector?,timeavg; interpolationmode=sample-hold);
        @statistic[share2](title="resource share, class 2"; record=vector?,timeavg; interpolationmode=sample-hold);

    gates:
        input in[];
        output out;
}