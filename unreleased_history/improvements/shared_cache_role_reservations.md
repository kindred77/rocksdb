Cloned block-based table factories now share enabled FileMetadata cache
reservations for the same cache instance, reducing per-column-family rounding
to dummy-entry granularity. Independent factory families and different caches
retain independent accounting. Disabled roles do not acquire managers.

Reader and metadata managers use the same clone-family lookup mechanism.
Expired weak entries are pruned on lookup; live managers retain their caches.
Readers keep a factory-local binding resolved at construction or preparation,
so configuring a clone's cache does not change its siblings' reader binding.
Opening an SST does not acquire the lookup mutex.

Changes visible to existing users: enabled metadata charging may admit more
column families under the same cache budget, while actual metadata usage and
capacity refusal remain accounted. The factory stores one additional shared
pointer, and each clone family stores a mutex and weak lookup entries, bounded
by the high-water mark of live cache/role bindings. No per-SST owner or format
change is introduced. An internal constant in column_family.cc restores the
previous independent FileMetadata manager policy.
