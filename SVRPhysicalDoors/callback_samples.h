#pragma once
#include <atomic>
#include <chrono>
#include <cstdint>

struct CallbackSamples {
 std::atomic_uint64_t count=0,totalNs=0,peakNs=0;
 void record(std::uint64_t ns){
  count.fetch_add(1,std::memory_order_relaxed);
  totalNs.fetch_add(ns,std::memory_order_relaxed);
  auto peak=peakNs.load(std::memory_order_relaxed);
  while(peak<ns && !peakNs.compare_exchange_weak(peak,ns,std::memory_order_relaxed)){}
 }
};
struct CallbackSample {
 CallbackSamples& samples;
 std::chrono::steady_clock::time_point start=std::chrono::steady_clock::now();
 ~CallbackSample(){
  samples.record(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now()-start).count());
 }
};
