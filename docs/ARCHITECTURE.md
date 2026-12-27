# Architecture

The C11 executable is a self-contained offline model and test driver. The abstract state sequence is DOWN → DISCOVERED → RANGED → OPERATIONAL. This is a deliberately simplified logical representation, not a full implementation of ITU-T optical activation states.

The model holds a fixed table of 8 T-CONTs and 16 GEM entries. A T-CONT is identified by its alloc ID. Each GEM entry links a port ID to an existing alloc ID and an abstract VLAN, and contains counters. Provisioning is rejected before the logical ONU becomes operational. Frame operations validate the port, VLAN and toy Ethernet frame bounds, then update counters. Reset atomically clears the local model in the single-threaded test driver.

## Boundaries

No real optical data, authentication, wire-format OMCI messages, hardware registers, PLOAM timing, line-rate DBA or physical MAC/PHY are modeled. The tested implementation uses a simulated event order, not measured optical timing. Logical ID ranges and frame sizes are lab constraints, not claims about all standards-compliant devices. Real GPON/XGS-PON hardware integration requires an authorized SDK, public standards and a separate isolated lab.

## Toolchain

OpenWrt SDK uses AArch64 little-endian LP64 Linux with musl. QEMU user-mode translates instructions and host syscalls; a Cortex-A53 or A55 selection constrains the guest instruction model. It does not supply cycle-accurate target silicon or emulate optical peripherals.
