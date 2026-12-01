// YihuDB: reuse the picker closure; never approximate it in the storage client.
#include "rocksdb/bounded_compaction.h"
#include <algorithm>
#include <limits>
#include <unordered_set>
#include "db/column_family.h"
#include "db/compaction/compaction_picker.h"
#include "db/db_impl/db_impl.h"
#include "db/version_set.h"
#include "file/filename.h"
namespace ROCKSDB_NAMESPACE {
Status PlanBoundedCompaction(DB* db, ColumnFamilyHandle* cf,
                            uint64_t after_seed, uint64_t initial_max, uint64_t max_input_bytes,
                            BoundedCompactionPlan* plan) {
  if (!db || !cf || !plan) return Status::InvalidArgument("invalid closure plan");
  auto* impl = static_cast<DBImpl*>(db->GetRootDB());
  auto* handle = static_cast<ColumnFamilyHandleImpl*>(cf);
  if (handle->db() != impl) return Status::InvalidArgument("foreign CF handle");
  InstrumentedMutexLock lock(impl->mutex());
  auto* cfd = handle->cfd();
  auto* version = cfd->current();
  auto* storage = version->storage_info();
  BoundedCompactionPlan result;
  uint64_t highest = 0;
  for (int level = 0; level < storage->num_levels(); ++level)
    for (const auto* file : storage->LevelFiles(level))
      highest = std::max(highest, file->fd.GetNumber());
  result.initial_max_file_number = initial_max ? initial_max : highest;
  for (int level = 0; level < storage->num_levels(); ++level)
    for (const auto* file : storage->LevelFiles(level)) {
      auto number = file->fd.GetNumber();
      if (number > after_seed && number <= result.initial_max_file_number &&
          (!result.seed_file_number || number < result.seed_file_number)) {
        result.seed_file_number = number;
        // Remember seed level; prefer the deepest complete budgeted closure.
        result.output_level = level;
      }
    }
  if (!result.seed_file_number) { *plan = std::move(result); return Status::OK(); }
  const int seed_level = result.output_level;
  for (int level = cfd->compaction_picker()->MaxOutputLevel();
       level >= seed_level; --level) {
    std::unordered_set<uint64_t> numbers{result.seed_file_number};
    std::vector<CompactionInputFiles> inputs;
    auto status = cfd->compaction_picker()->SanitizeAndConvertCompactionInputFiles(
        &numbers, level, version, &inputs);
    if (!status.ok()) return status;
    uint64_t bytes = 0;
    bool fits = true;
    for (const auto& input : inputs) for (const auto* file : input.files) {
      if (file->fd.GetFileSize() > max_input_bytes - bytes) {
        fits = false;
        break;
      }
      bytes += file->fd.GetFileSize();
    }
    if (!fits) continue;
    result.input_bytes = bytes;
    result.output_level = level;
    for (const auto& input : inputs) for (const auto* file : input.files)
      result.input_files.push_back(MakeTableFileName(file->fd.GetNumber()));
    *plan = std::move(result);
    return Status::OK();
  }
  return Status::MemoryLimit("native compaction closure exceeds input budget");
}
}
