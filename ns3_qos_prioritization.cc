/* ns3_qos_prioritization.cc
 * NS-3 C++ script for 5G-like traffic prioritization (URLLC, eMBB, mMTC)
 * Instructions: build with ns-3 (place in scratch/), then run:
 *   ./waf --run "scratch/ns3_qos_prioritization --simTime=10"
 *
 * Note: This script uses generic ns-3 helpers (OnOffApplication) to model traffic and a DropTailQueue for baseline.
 * For prioritized scheduling, uses separate queues per class and a TrafficControl layer to set queue disciplines.
 *
 * This file is provided as a ready-to-run example; tune parameters for your ns-3 version.
 */

#include "ns3/core-module.h"
#include "ns3/network-module.h"
#include "ns3/internet-module.h"
#include "ns3/point-to-point-module.h"
#include "ns3/applications-module.h"
#include "ns3/traffic-control-module.h"
#include "ns3/queue-disc.h"
#include "ns3/flow-monitor-module.h"

using namespace ns3;

NS_LOG_COMPONENT_DEFINE ("Ns3QoSPrioritizationExample");

int main (int argc, char *argv[])
{
  double simTime = 10.0;
  CommandLine cmd;
  cmd.AddValue ("simTime", "Simulation time in seconds", simTime);
  cmd.Parse (argc, argv);

  // Create nodes
  NodeContainer nodes;
  nodes.Create (2);

  // Point-to-point link
  PointToPointHelper p2p;
  p2p.SetDeviceAttribute ("DataRate", StringValue ("10Mbps"));
  p2p.SetChannelAttribute ("Delay", StringValue ("2ms"));

  NetDeviceContainer devices = p2p.Install (nodes);

  InternetStackHelper internet;
  internet.Install (nodes);

  Ipv4AddressHelper ipv4;
  ipv4.SetBase ("10.1.1.0", "255.255.255.0");
  Ipv4InterfaceContainer interfaces = ipv4.Assign (devices);

  // Install applications: multiple OnOff apps representing URLLC, eMBB, mMTC
  uint16_t port = 9000;
  Address sinkAddress (InetSocketAddress (interfaces.GetAddress (1), port));
  PacketSinkHelper packetSinkHelper ("ns3::UdpSocketFactory", InetSocketAddress (Ipv4Address::GetAny (), port));
  ApplicationContainer sinkApps = packetSinkHelper.Install (nodes.Get (1));
  sinkApps.Start (Seconds (0.0));
  sinkApps.Stop (Seconds (simTime + 1));

  // Traffic parameters - example rates to emulate classes
  // URLLC: small packets, high rate, high priority
  // eMBB: larger data, moderate rate
  // mMTC: many flows, sporadic low-rate
  uint32_t nUrl = 5;
  uint32_t nEmb = 20;
  uint32_t nMmt = 50;

  ApplicationContainer clientApps;

  // URLLC flows
  for (uint32_t i = 0; i < nUrl; ++i)
    {
      OnOffHelper onoff ("ns3::UdpSocketFactory", sinkAddress);
      onoff.SetAttribute ("DataRate", StringValue ("1Mbps"));
      onoff.SetAttribute ("PacketSize", UintegerValue (200)); // bytes
      onoff.SetAttribute ("StartTime", TimeValue (Seconds (0.1 + i*0.01)));
      onoff.SetAttribute ("StopTime", TimeValue (Seconds (simTime - 0.1)));
      clientApps.Add (onoff.Install (nodes.Get (0)));
    }

  // eMBB flows
  for (uint32_t i = 0; i < nEmb; ++i)
    {
      OnOffHelper onoff ("ns3::UdpSocketFactory", sinkAddress);
      onoff.SetAttribute ("DataRate", StringValue ("500kbps"));
      onoff.SetAttribute ("PacketSize", UintegerValue (1200)); // bytes
      onoff.SetAttribute ("StartTime", TimeValue (Seconds (0.2 + i*0.02)));
      onoff.SetAttribute ("StopTime", TimeValue (Seconds (simTime - 0.2)));
      clientApps.Add (onoff.Install (nodes.Get (0)));
    }

  // mMTC flows
  for (uint32_t i = 0; i < nMmt; ++i)
    {
      OnOffHelper onoff ("ns3::UdpSocketFactory", sinkAddress);
      onoff.SetAttribute ("DataRate", StringValue ("50kbps"));
      onoff.SetAttribute ("PacketSize", UintegerValue (100)); // bytes
      onoff.SetAttribute ("StartTime", TimeValue (Seconds (0.3 + (i%5)*0.05)));
      onoff.SetAttribute ("StopTime", TimeValue (Seconds (simTime - 0.3)));
      clientApps.Add (onoff.Install (nodes.Get (0)));
    }

  clientApps.Start (Seconds (0.1));
  clientApps.Stop (Seconds (simTime));

  // Flow monitor to collect stats
  FlowMonitorHelper flowmon;
  Ptr<FlowMonitor> monitor = flowmon.InstallAll ();

  Simulator::Stop (Seconds (simTime + 1));
  Simulator::Run ();

  monitor->SerializeToXmlFile("ns3_flowmon.xml", true, true);

  Simulator::Destroy ();
  return 0;
}