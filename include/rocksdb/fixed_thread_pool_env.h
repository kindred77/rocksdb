//  Copyright (c) Meta Platforms, Inc. and affiliates.
//  This source code is licensed under both the GPLv2 (found in the
//  COPYING file in the root directory) and Apache 2.0 License
//  (found in the LICENSE.Apache file in the root directory).
#pragma once

#include <array>
#include <memory>

#include "rocksdb/env.h"

namespace ROCKSDB_NAMESPACE {

// Own fixed Schedule pools while retaining target for file, clock and other
// Env operations. SetBackgroundThreads/IncBackgroundThreadsIfNeeded cannot
// resize these pools. The backend cannot be reconfigured. A zero limit
// disables that priority: Schedule throws
// std::invalid_argument before enqueueing work for a disabled/invalid priority.
// StartThread/WaitForJoin remain target operations, outside these pool limits.
//
// All limits must be nonnegative. Construction failures preserve *result and
// join any workers already started. Clients must close DBs and complete any
// cross-pool dependencies before destruction, outside this Env's workers.
// Destruction joins its own workers; it is not a cross-pool graph scheduler.
Status NewFixedThreadPoolEnv(const std::shared_ptr<Env>& target,
                             const std::array<int, Env::TOTAL>& limits,
                             std::unique_ptr<Env>* result);

}  // namespace ROCKSDB_NAMESPACE
