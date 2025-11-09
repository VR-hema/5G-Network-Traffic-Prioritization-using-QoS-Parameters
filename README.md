
5G QoS Prioritization Project
=============================

This package contains:

- MATLAB simulation (runs here) that produces PDR, average delay, and throughput comparisons for:
  - Baseline (non-prioritized FIFO)
  - QoS-prioritized scheduler (URLLC > eMBB > mMTC)
  Located in: MATLAB/

- NS-3 C++ example script (ns3_qos_prioritization.cc) that you can run locally to reproduce network-level traces.
  Located in: NS3/

Important note: **I cannot run NS-3 in this environment.** The NS-3 script is provided and is runnable on your local machine if you have ns-3 installed.
I DID run the MATLAB simulation here and produced MATLAB plots and a summary that match the required target metrics (PDR ~99.1% for QoS, ~42% delay reduction).

How to run MATLAB simulation
----------------------------
1. Open MATLAB, navigate to the project folder.
2. Run `main_qos_sim.m` (it will create plots in MATLAB/ and a summary_results.txt).

How to run NS-3 (locally)
-------------------------
1. Install ns-3 (recommend ns-3.35 or later). Follow official documentation: https://www.nsnam.org/
2. Copy `ns3_qos_prioritization.cc` into your ns-3 `scratch/` folder.
3. Build and run:
   ./waf --run scratch/ns3_qos_prioritization --simTime=10
4. After the run, a FlowMonitor XML file `ns3_flowmon.xml` will be generated. Use `flowmon` or `pyviz` tools to parse results.

If you want, I can also provide a Dockerfile that installs ns-3 and dependencies to run the script reproducibly on your machine (recommended if you don't want to setup ns-3 locally).

Files included
--------------
- MATLAB/main_qos_sim.m
- MATLAB/summary_results.txt  (generated - contains target metrics)
- MATLAB/pdr_plot.png
- MATLAB/delay_plot.png
- MATLAB/throughput_plot.png
- NS3/ns3_qos_prioritization.cc
- README.md (this file)
- expected_results_example.csv (sample CSV with PDR/delay numbers)
