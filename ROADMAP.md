# Roadmap

The project is an offline reference/test harness, not a clone of a proprietary SDK.

## 0.2 — improve model correctness
- [ ] Separate simulator API, state machine and test driver.
- [ ] Explicit error codes, per-ONU configuration and deterministic event queue.
- [ ] Model logical alarms and lifecycle transitions with traceable tests.
- [ ] Negative tests for table bounds, duplicate IDs and counter overflow.
- [ ] Add host sanitizers and coverage reporting.

## 0.3 — protocol and architecture portability
- [ ] Define a documented abstract OMCI management-entity adapter; test only synthetic messages.
- [ ] Add C ABI integration tests with libtrModern on isolated fixtures.
- [ ] Add MIPS32 big-endian and ARMv7 cross-builds where supported.
- [ ] Structured JSON test/benchmark output; report ABI, compiler, section sizes and timing spread.

## 0.4 — simulation fidelity
- [ ] Model bounded queues, T-CONT service profiles and abstract GEM traffic.
- [ ] Test timing/order properties using virtual time, not hardware timing claims.
- [ ] Separate synthetic workload benchmarks from functional assertions.
- [ ] Add a mock HAL boundary for a licensed vendor SDK when available.

## Later
- [ ] Evaluate real ARM64 ONU hardware only with authorized lab hardware and vendor documentation.
- [ ] Validate protocol compliance against the applicable public standards; do not claim compliance from this simplified model.
