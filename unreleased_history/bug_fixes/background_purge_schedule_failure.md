Background purge now publishes its scheduled count only after successful Env
submission. If submission throws, it drains the existing cleanup queues inline
outside the DB mutex instead of leaking a scheduled count or propagating the
submission exception from iterator cleanup. An extra caller registration keeps
Close from retiring the DB before the inline caller reacquires its mutex.

Purge completion and temporary unlocks use existing mutex RAII so their lock
and counter lifetimes remain paired. Normal queue parameters and cleanup
parallelism are unchanged. Changes visible to existing users: under a rejected
submission, the requesting thread may perform cleanup I/O and take longer even
when unnecessary blocking I/O is normally avoided. No extra thread, persistent
queue or DB background error is introduced by that rejection. This does not
promise recovery from arbitrary exceptions inside cleanup or external callbacks.
