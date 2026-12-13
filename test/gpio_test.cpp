#include <optional>

#include "gtest/gtest.h"
#include "roo_control/selector/gpio_connector.h"
#include "roo_control/switch/gpio_relay.h"

namespace {

struct PinModeCall {
  uint8_t pin;
  uint8_t mode;
};

std::optional<PinModeCall> last_pin_mode;

}  // namespace

extern "C" void __real_pinMode(uint8_t pin, uint8_t mode);

// Records the requested mode, which the ESP32 host emulator does not retain.
extern "C" void __wrap_pinMode(uint8_t pin, uint8_t mode) {
  last_pin_mode = PinModeCall{pin, mode};
  __real_pinMode(pin, mode);
}

namespace roo_control {
namespace {

// Verifies connector construction leaves the pin alone and begin() applies the
// requested input mode.
TEST(GpioConnectorTest, ConfiguresInputOnBegin) {
  constexpr uint8_t kPin = 18;
  last_pin_mode.reset();

  GpioConnector connector(kPin);
  EXPECT_FALSE(last_pin_mode.has_value());

  connector.begin(INPUT_PULLUP);
  ASSERT_TRUE(last_pin_mode.has_value());
  EXPECT_EQ(kPin, last_pin_mode->pin);
  EXPECT_EQ(INPUT_PULLUP, last_pin_mode->mode);
}

// Verifies relay construction preserves the pin mode and level and begin()
// configures the output with its initial state.
TEST(GpioRelayTest, ConfiguresAndDrivesOutputOnBegin) {
  constexpr uint8_t kPin = 19;
  pinMode(kPin, OUTPUT);
  digitalWrite(kPin, LOW);
  last_pin_mode.reset();

  GpioRelay relay(kPin);
  EXPECT_FALSE(last_pin_mode.has_value());
  EXPECT_EQ(LOW, digitalRead(kPin));

  relay.begin(BINARY_STATE_HIGH);
  ASSERT_TRUE(last_pin_mode.has_value());
  EXPECT_EQ(kPin, last_pin_mode->pin);
  EXPECT_EQ(OUTPUT, last_pin_mode->mode);

  BinaryLogicalState state = BINARY_STATE_LOW;
  ASSERT_TRUE(relay.getState(state));
  EXPECT_EQ(BINARY_STATE_HIGH, state);

  EXPECT_TRUE(relay.setState(BINARY_STATE_LOW));
  ASSERT_TRUE(relay.getState(state));
  EXPECT_EQ(BINARY_STATE_LOW, state);
}

}  // namespace
}  // namespace roo_control
