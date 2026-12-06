File metadata cache admission now preserves existing usage and reservations
when cache capacity rejects a new file. VersionBuilder also keeps a local owner
until its added-file container takes ownership, so allocation exceptions during
container growth release the file and its admitted charge.

Changes visible to existing users: enabled FileMetadata charging no longer
leaves phantom usage after a rejected addition. The existing observed-usage
UpdateCacheReservation and handle-based MakeCacheReservation contracts are
unchanged. The new internal TryReserveMemory operation commits usage only on
success and does not allocate a persistent per-file reservation handle. With
FileMetadata charging disabled, file construction still gains exception-safe
local ownership, without additional heap allocations or cache bookkeeping.
