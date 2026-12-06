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

An explicit allocator overload now shares MemoryAllocator across all queue
priorities. Queue-state objects, stable job blocks and all deque element/map
allocations use that allocator. Detached cancellation cohorts retain it until
their final slot retires, including when a callback destroys the Env. Admission
failure leaves existing jobs and caller captures intact; it propagates rather
than silently dropping work. This hook does not provide automatic resource
pressure retry. Worker resources, Env/Impl objects and user argument/capture
storage are outside its accounting.

Changes visible to existing users of ordinary pools: no allocator is installed
by default. Queue storage gains one shared_ptr per pool and the deque carries
a stateful allocator pointer; batch slot layout and job handoff are unchanged.
The individual-node rollback retains an allocator owner per node. These costs
are independent of the number of jobs in the default batch path. No new worker,
callback wrapper or per-key state is introduced.
