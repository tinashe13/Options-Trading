Architecture overview
=====================

- Single-writer multi-reader SPSC queues between stages (md -> pricing -> risk -> strategy -> exec).
- Hot path: lock-free, preallocated, no exceptions, no RTTI.
- Sidecar LLM service is async and never in the hot path.

