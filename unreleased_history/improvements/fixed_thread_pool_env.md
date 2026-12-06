NewFixedThreadPoolEnv creates an Env with owned, fixed Schedule pools for each
configured priority, reusing ThreadPoolImpl including tagged cancellation and
queue accounting. Per-DB attempts to resize pools do not affect their limits
or the target Env's pools. Zero disables a priority; scheduling into disabled
or invalid priorities throws before enqueueing work.

The wrapper retains the target and preserves its FileSystem and SystemClock
interfaces. Backend reconfiguration is rejected. Construction failures keep
the output owner unchanged and join workers already started. Clients must
close DBs and finish cross-pool dependencies before destroying the Env, outside
its workers. StartThread, thread-list observations and other auxiliary target
facilities remain delegated, outside these Schedule quotas.

Changes visible to existing users: existing Env implementations are unchanged.
Users selecting this factory get fixed pools with constant per-Env bookkeeping
and startup thread costs, rather than mutable target pools. The explicit CPU
priority Status overload reports NotSupported outside Linux, matching the
actual port support. This facility does not bound queued jobs or process RSS.
