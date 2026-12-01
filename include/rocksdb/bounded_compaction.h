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
};
// Caller excludes writers and pauses/drains background work until CompactFiles
// returns. This does not pin a version across independent external mutations.
// SanitizeAndConvert internally uses whole-CF metadata: caller must reserve it.
Status PlanBoundedCompaction(DB* db, ColumnFamilyHandle* cf,
                            uint64_t after_seed, uint64_t initial_max, uint64_t max_input_bytes,
                            BoundedCompactionPlan* plan);
}
