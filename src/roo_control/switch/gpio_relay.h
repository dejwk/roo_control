#pragma once

#include <Arduino.h>

#include "roo_control/switch/switch.h"

namespace roo_control {

/// Drives a relay directly through an Arduino GPIO pin.
///
/// begin() and setState() drive the pin immediately. To reduce relay wear
/// when power interruptions reset the controller, set the off level with
/// begin() and restore its saved state through an InertBinarySwitch. The
/// wrapper waits one inertia interval from construction before it can
/// first drive the relay.
class GpioRelay : public BinarySwitch {
 public:
  /// Creates a relay for @p pin. Call begin() to set the startup level.
  GpioRelay(uint8_t pin) : pin_(pin) {}

  /// Configures the pin as an output and applies the initial state.
  /// Call during setup before reading or writing the pin.
  void begin(BinaryLogicalState initial_state = BINARY_STATE_LOW) {
    pinMode(pin_, OUTPUT);
    digitalWrite(pin_, initial_state);
  }

  /// Drives the pin to @p state and returns true if the readback matches.
  bool setState(BinaryLogicalState state) override {
    digitalWrite(pin_, state);
    return digitalRead(pin_) == state;
  }

  /// Reads the current digital level of the pin.
  bool getState(BinaryLogicalState& result) const override {
    result = (BinaryLogicalState)digitalRead(pin_);
    return true;
  }

 private:
  uint8_t pin_;
};

}  // namespace roo_control
