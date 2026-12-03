#pragma once

#include "esphome/core/hal.h"

#include <cmath>

namespace esphome {

inline float valid_or_hold(float x, float min_value, float max_value, float last_state, uint32_t &last_valid_at,
                           uint32_t hold_ms) {
  if (std::isnan(x)) {
    return x;
  }
  if (x >= min_value && x <= max_value) {
    last_valid_at = millis();
    return x;
  }
  if (last_valid_at != 0 && millis() - last_valid_at < hold_ms) {
    return last_state;
  }
  return NAN;
}

}  // namespace esphome
