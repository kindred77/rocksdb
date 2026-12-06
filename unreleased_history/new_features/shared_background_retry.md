Add an opt-in background retry facility to WriteBufferManager's existing shared
coordinator and FlushInitiator lifetime registry. Pending work is independent of
memtable ranking and flush policy; repeated requests use one non-allocating
state bit, and deregistration drains pinned callbacks before clearing it.
Enable before the first registration. The adapter must only try its DB mutex,
clear pending under that mutex before retrying, and never throw or block the
coordinator. The default remains disabled; DB scheduling and production queue
quota integration are separate work, not enabled by this API alone.
