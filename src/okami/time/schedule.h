
#pragma once

#include <okami/time/date.h>
#include <okami/time/frequency.h>

namespace okami {
namespace time {
  
  class schedule {
  public:
    schedule(
      const date& start, 
      const date& end, 
      frequency freq, 
      const date& first = date(), 
      const  date& penultimate = date());
      
    virtual ~schedule() = default;
  };

} // namespace time
} // namespace okami