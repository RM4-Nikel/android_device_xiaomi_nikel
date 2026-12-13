# Device-local network thermal control

The stock thermal daemon imports ifc_set_throttle. Its old netd socket command is absent in Pie. A targeted linker shim sends a fixed-size bounded request to nikel-throttled, which authenticates SO_PEERCRED (system/root only), validates interface names and rates, and runs the existing tc binary with direct argv, never a shell.

TX uses real HTB shaping under reserved handle 4e4b:. RX uses ingress policing under reserved priority 21071, rather than the old shared ifb0 shaper. A rate of -1 clears the corresponding owned rule; zero/invalid rates are rejected. Unrelated non-default root qdiscs are not replaced. The helper retains an empty ingress qdisc rather than deleting unrelated filters. It does not change any rule until a valid explicit request arrives. Kernel/command failures are propagated; a partial failed configuration triggers best-effort removal of owned rules, with the original failure returned.

The helper runs as system with only NET_ADMIN capability and dedicated SELinux policy. Ambient capabilities in the Nikel kernel preserve NET_ADMIN for tc. The socket read is bounded and each request has a three-second command budget plus one second for error cleanup. No global netd patch or successful no-op ABI implementation is used. Runtime rate/clear tests remain necessary.
