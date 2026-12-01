// Copyright 2025-present the zvec project
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.
#pragma once

#include <cstdint>
#include <zvec/core/framework/index_error.h>
#include <zvec/core/framework/index_filter.h>

namespace zvec {
namespace core {

enum class MergeFilterBy { kDocumentSlot, kProviderKey };

// Framework reducers accept external keys. Index::merge filters document rows.
inline int KeepMergeSlot(const IndexFilter &filter, MergeFilterBy by,
                         uint64_t source_base, uint64_t ordinal, uint64_t key,
                         bool *keep) {
  const uint64_t id =
      by == MergeFilterBy::kDocumentSlot || key == UINT64_MAX ? ordinal : key;
  if (id > UINT64_MAX - source_base) return IndexError_Overflow;
  *keep = !filter(source_base + id);
  return 0;
}

// Kept holes occupy a document ID. Only live vectors yield an ID to write.
class MergeDocumentSlots {
 public:
  explicit MergeDocumentSlots(uint32_t output_base = 0) : size_(output_base) {}

  int visit(bool keep, uint64_t key, uint32_t *output_id) {
    *output_id = UINT32_MAX;
    if (!keep) return 0;
    if (size_ == UINT32_MAX) return IndexError_Overflow;
    if (key != UINT64_MAX) *output_id = size_;
    ++size_;
    return 0;
  }

  uint32_t size() const {
    return size_;
  }

 private:
  uint32_t size_;
};

}  // namespace core
}  // namespace zvec
