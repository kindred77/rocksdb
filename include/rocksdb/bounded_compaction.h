// YihuDB: value-only planning of one native-authoritative compaction closure.
#pragma once
#include <cstdint>
#include <string>
#include <vector>
#include "rocksdb/db.h"
namespace ROCKSDB_NAMESPACE {
struct BoundedCompactionPlan {
  uint64_t initial_max_file_number = 0;
  uint64_t seed_file_number = 0;
  uint64_t input_bytes = 0;
  int output_level = 0;
  std::vector<std::string> input_files;
  // Candidate exclusions in this planning call, not unique files across calls
  // or measured physical IO/bytes saved.
  uint64_t clean_seed_candidates_skipped = 0;
};
// GC may avoid immutable files proven to contain no reclaimable versions.
// Rewrite-all retains explicit physical rewrite semantics for other callers.
enum class BoundedCompactionPurpose { kRewriteAll, kReclaimObsoleteVersions };
struct BoundedCompactionProbe {
  uint64_t initial_max_file_number = 0;
  uint64_t candidate_files = 0;
  uint64_t clean_seed_candidates_skipped = 0;
};
// Fixed auxiliary storage, one current Version under the DB mutex, no Pause.
// No submission plan escapes. Zero only covers this observation's seed range;
// later flush/compaction outputs require a later pass. This is not a drain.
Status ProbeBoundedCompactionCandidates(
    DB* db, ColumnFamilyHandle* cf, uint64_t after_seed, uint64_t initial_max,
    BoundedCompactionProbe* probe,
    BoundedCompactionPurpose purpose = BoundedCompactionPurpose::kRewriteAll);
// Caller excludes writers and pauses/drains background work until CompactFiles
// returns. This does not pin a version across independent external mutations.
// SanitizeAndConvert internally uses whole-CF metadata: caller must reserve it.
Status PlanBoundedCompaction(DB* db, ColumnFamilyHandle* cf,
                            uint64_t after_seed, uint64_t initial_max, uint64_t max_input_bytes,
                            BoundedCompactionPlan* plan,
                            BoundedCompactionPurpose purpose =
                                BoundedCompactionPurpose::kRewriteAll);
}
