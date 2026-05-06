#include "ns3/core-module.h"
#include "ns3/network-module.h"
#include "ns3/mobility-module.h"
#include "ns3/wifi-module.h"
#include "ns3/internet-module.h"
#include "ns3/applications-module.h"
#include "ns3/flow-monitor-module.h"
#include "ns3/yans-wifi-helper.h"

using namespace ns3;

int main(int argc, char *argv[])
{
    uint32_t maxNodes = 30; 
    double simTime = 10.0;
    
    Config::SetDefault("ns3::WifiRemoteStationManager::RtsCtsThreshold",StringValue("2346")); 

    for (uint32_t n = 2; n <= maxNodes; n++) 
    {
        std::cout << "\nSimulation with " << n << " nodes\n";

        NodeContainer nodes;
        nodes.Create(n);  

        WifiHelper wifi;
        wifi.SetStandard(WIFI_STANDARD_80211b); 

        YansWifiChannelHelper channel;
        channel.SetPropagationDelay("ns3::ConstantSpeedPropagationDelayModel"); 
        channel.AddPropagationLoss("ns3::FriisPropagationLossModel");

        YansWifiPhyHelper phy;
        phy.SetChannel(channel.Create()); 

        WifiMacHelper mac; 
        mac.SetType("ns3::AdhocWifiMac"); 

        NetDeviceContainer devices = wifi.Install(phy, mac, nodes);

        MobilityHelper mobility;
        mobility.SetPositionAllocator("ns3::GridPositionAllocator",
                                    "MinX", DoubleValue(0.0),
                                    "MinY", DoubleValue(0.0),
                                    "DeltaX", DoubleValue(5.0), 
                                    "DeltaY", DoubleValue(5.0),
                                    "GridWidth", UintegerValue(10),
                                    "LayoutType", StringValue("RowFirst"));

        mobility.SetMobilityModel("ns3::ConstantPositionMobilityModel");

        mobility.Install(nodes);

        InternetStackHelper stack;
        stack.Install(nodes); 
        Ipv4AddressHelper address;
        address.SetBase("10.1.0.0", "255.255.0.0");
        Ipv4InterfaceContainer interfaces = address.Assign(devices);

        uint16_t port = 9; 

        UdpEchoServerHelper echoServer(port);
        ApplicationContainer serverApp = echoServer.Install(nodes.Get(0)); 

        serverApp.Start(Seconds(1.0));
        serverApp.Stop(Seconds(simTime));


        for (uint32_t i = 1; i < n; i++) 
        {
            UdpEchoClientHelper echoClient(interfaces.GetAddress(0), port);

            echoClient.SetAttribute("MaxPackets", UintegerValue(100));
            echoClient.SetAttribute("Interval", TimeValue(Seconds(0.05)));
            echoClient.SetAttribute("PacketSize", UintegerValue(1024));

            ApplicationContainer app = echoClient.Install(nodes.Get(i));

            app.Start(Seconds(2.0 + i * 0.01));
            app.Stop(Seconds(simTime));
        }

        FlowMonitorHelper flowmon;
        Ptr<FlowMonitor> monitor = flowmon.InstallAll();

        Simulator::Stop(Seconds(simTime));
        Simulator::Run();

        monitor->CheckForLostPackets();

        auto stats = monitor->GetFlowStats(); 

        double totalThroughput = 0;
        double totalDelay = 0;
        uint64_t totalTx = 0;
        uint64_t totalRx = 0;
        uint64_t totalLost = 0;

        for (auto &flow : stats)
        {
            double time = simTime - 1.0; 

            double throughput = flow.second.rxBytes * 8.0 / time / 1e6;

            totalThroughput += throughput;

            if (flow.second.rxPackets > 0)
            {
                totalDelay += flow.second.delaySum.GetSeconds() / flow.second.rxPackets;
            }

            totalTx += flow.second.txPackets; 
            totalRx += flow.second.rxPackets; 
            totalLost += flow.second.lostPackets; 
        }

        double avgThroughput = stats.size() > 0 ? totalThroughput / stats.size() : 0;
        double avgDelay = (stats.size() > 0) ? totalDelay / stats.size() : 0;

        double pdr = (totalTx > 0) ? (double)totalRx / totalTx : 0;
        
        double collisionRate = (totalTx > 0) ? (double)(totalTx - totalRx) / totalTx : 0;

        double dropRate = (totalTx > 0) ? (double)totalLost / totalTx : 0;

        std::cout << "Throughput: " << avgThroughput << " Mbps\n";
        std::cout << "PDR: " << pdr << "\n";
        std::cout << "Avg Delay: " << avgDelay << " s\n";
        std::cout << "Collision Rate: " << collisionRate << "\n";
        std::cout << "Drop Rate: " << dropRate << "\n";

        Simulator::Destroy(); 
    }

    return 0;
}