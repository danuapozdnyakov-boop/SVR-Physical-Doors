#pragma once
#include <atomic>
#include <memory>
#include <vector>

// One writer under stateMutex. Readers keep immutable views across publication.
// Compare the input sequence, preserving map/set duplicate-key semantics exactly.
template<class Collection, class Entry>
struct SnapshotCache {
 std::vector<Entry> previous;
 std::shared_ptr<const Collection> published;
 bool Publish(std::vector<Entry>& entries, std::atomic<std::shared_ptr<const Collection>>& target){
  if(target.load(std::memory_order_acquire)==published && entries==previous)return false;
  auto next=std::make_shared<const Collection>(entries.begin(),entries.end());
  target.store(next,std::memory_order_release);
  published=std::move(next);
  previous.swap(entries);
  return true;
 }
};
