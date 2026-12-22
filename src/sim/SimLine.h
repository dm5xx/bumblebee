#pragma once

// Simulation only: compiled when platformio.ini sets BUMBLEBXX_SIMULATION (env wt32_eth01_sim, and the native tests).
#if BUMBLEBXX_SIMULATION

#include <cstddef>
#include <cstdint>

namespace bumblebxx {

// What is wrong on the simulated serial lines and with the devices on them (sim/Simulation "line" selection).
enum class SimFault : uint8_t {
  None,          // clean line, everything answers
  SlowRig,       // answers come late
  Noise,         // single bytes are damaged or lost
  Busy,          // CI-V: the operator turns the dial all the time (transceive bursts, collisions); CAT: "?;" now and then
  NoEcho,        // CI-V interface that hides the own bytes
  WrongBaud,     // baud rates differ: only garbage arrives on both sides
  WrongAddress,  // CI-V: the device has another address than configured
  Standby,       // device off, the line itself (and the CI-V echo) still works
  Limited,       // the rig refuses every optional query (older firmware)
};

// One serial line between the firmware and a simulated device, with the timing of a real one: every byte takes its
// start, data and stop bits, the device needs time to answer, and what arrives while nobody reads fills a receive
// buffer of the size the Arduino core uses (256 bytes); more is lost.
// Bus = true is the one-wire CI-V bus: the firmware receives its own bytes (echo), the device waits for a free bus,
// and bytes sent at the same time destroy each other (wired AND). A device that sees its frame destroyed sends the
// jammer FC x5 and repeats the frame. Bus = false is RS-232: both directions are independent, no echo.
// No framework: time comes from clock (microseconds, may wrap).
class SimLine {
 public:
  using Clock = uint32_t (*)();

  static constexpr size_t kRxBuffer = 256;
  static constexpr size_t kMaxDeviceFrame = 48;
  // Not measured on a rig: assumed time between the end of a request and the start of the answer.
  static constexpr uint32_t kReplyDelayUs = 5000;
  static constexpr uint32_t kSlowReplyDelayUs = 150000;
  // One byte in this many is damaged or lost with SimFault::Noise.
  static constexpr uint32_t kNoiseOneIn = 100;

  struct Stats {
    uint32_t collisions = 0;  // device frames destroyed on the bus
    uint32_t damaged = 0;     // bytes changed or lost by noise or a wrong baud rate
    uint32_t overruns = 0;    // bytes lost because the receive buffer was full
  };

  // baud: the setting of the port's user, read on every transfer. stopBits nullptr = 1.
  SimLine(bool bus, const uint32_t& baud, const uint8_t* stopBits, Clock clock)
      : bus_(bus), baud_(baud), stopBits_(stopBits), clock_(clock) {}

  void reset();
  void setFault(SimFault fault) { fault_ = fault; }
  SimFault fault() const { return fault_; }
  const Stats& stats() const { return stats_; }

  // The firmware sends. data is changed in place to what the device receives; returns that length.
  size_t hostWrite(uint8_t* data, size_t length);
  // The firmware reads what has arrived by now.
  size_t hostRead(uint8_t* out, size_t capacity);
  // The device sends: after everything sent so far, plus the answer delay. Dropped when its queue is full.
  void deviceWrite(const uint8_t* data, size_t length);

  uint32_t byteTimeUs() const;

 private:
  static constexpr size_t kHostBuffer = 128;
  static constexpr size_t kDeviceQueue = 6;

  struct Frame {
    uint8_t data[kMaxDeviceFrame];
    uint8_t length;
    uint64_t notBefore;
  };

  uint64_t now();
  // Brings the line to time t: starts queued device frames and moves arrived bytes into the receive buffer.
  void advance(uint64_t t);
  void receive(uint8_t byte);
  bool damage(uint8_t& byte);  // false: the byte is lost
  uint32_t random();
  bool enqueue(const uint8_t* data, size_t length, uint64_t notBefore);

  const bool bus_;
  const uint32_t& baud_;
  const uint8_t* stopBits_;
  const Clock clock_;
  SimFault fault_ = SimFault::None;
  Stats stats_;

  uint64_t time_ = 0;
  uint32_t lastClock_ = 0;
  uint32_t random_ = 0x2545F491;

  // Receive buffer of the firmware's UART.
  uint8_t rx_[kRxBuffer] = {};
  size_t rxHead_ = 0;
  size_t rxCount_ = 0;

  // Echo bytes on the way; hostNext_ is the arrival time of the next one.
  uint8_t host_[kHostBuffer] = {};
  size_t hostLength_ = 0;
  size_t hostSent_ = 0;
  uint64_t hostNext_ = 0;
  uint64_t hostEnd_ = 0;

  Frame queue_[kDeviceQueue] = {};
  size_t queueHead_ = 0;
  size_t queueCount_ = 0;
  // The frame at the head is on the line; deviceNext_ is the arrival time of its next byte.
  bool sending_ = false;
  bool destroyed_ = false;
  size_t deviceSent_ = 0;
  uint64_t deviceNext_ = 0;
  uint64_t deviceEnd_ = 0;
};

}  // namespace bumblebxx

#endif  // BUMBLEBXX_SIMULATION
