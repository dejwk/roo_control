#include <Arduino.h>

#include "roo_control/selector/selector.h"

namespace roo_control {

/// Simple, raw, Arduino GPIO-pin-connected logical sensor.
class GpioConnector : public BinarySelector {
 public:
  /// Creates a selector for @p pin with the optional @p pull_mode.
  GpioConnector(uint8_t pin) : pin_(pin) {}

  /// Configures the pin as an input with the selected pull mode.
  /// Call during setup before reading the pin.
  void begin(int pull_mode = 0) { pinMode(pin_, INPUT | pull_mode); }

  /// Reads the current digital level of the pin.
  bool getState(BinaryLogicalState& result) const override {
    result = (BinaryLogicalState)digitalRead(pin_);
    return true;
  }

 private:
  uint8_t pin_;
};

}  // namespace roo_control
