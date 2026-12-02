#include "snapshot_cache.h"
#include <unordered_map>
#include <unordered_set>
#include <cassert>
#include <cstdio>
int main(){
 using Set=std::unordered_set<unsigned>;
 std::atomic<std::shared_ptr<const Set>> target{std::make_shared<const Set>()};
 SnapshotCache<Set,unsigned> cache;
 std::vector<unsigned> entries{1,2};assert(cache.Publish(entries,target));auto held=target.load();
 entries={1,2};assert(!cache.Publish(entries,target));assert(target.load()==held);
 entries={1,1};assert(cache.Publish(entries,target));assert(target.load()->size()==1);assert(held->contains(2));
 entries={1,1};assert(!cache.Publish(entries,target));
 target.store(std::make_shared<const Set>());assert(cache.Publish(entries,target));assert(target.load()->contains(1));
 entries={};assert(cache.Publish(entries,target));assert(target.load()->empty());assert(held->size()==2);
 using Map=std::unordered_map<void*,std::shared_ptr<unsigned>>;
 using Entry=std::pair<void*,std::shared_ptr<unsigned>>;
 std::atomic<std::shared_ptr<const Map>> palms{std::make_shared<const Map>()};SnapshotCache<Map,Entry> palmCache;
 int key=0;auto first=std::make_shared<unsigned>(1),replacement=std::make_shared<unsigned>(2);
 std::vector<Entry> states{{&key,first}};assert(palmCache.Publish(states,palms));auto reader=palms.load();
 states={{&key,first}};assert(!palmCache.Publish(states,palms));
 states={{&key,replacement}};assert(palmCache.Publish(states,palms));assert(reader->at(&key)==first);assert(palms.load()->at(&key)==replacement);
 states={{&key,first},{&key,replacement}};assert(palmCache.Publish(states,palms));assert(palms.load()->at(&key)==first);
 states={};assert(palmCache.Publish(states,palms));assert(palms.load()->empty());assert(reader->size()==1);
 puts("PASS: unchanged snapshots reused; removal, duplicates, body identity replacement, reset and retained reader views");
}
