#pragma once

#include <Arduino.h>

class ImuMuxSelector {
 public:
  struct Pins {
    uint8_t a0;
    uint8_t a1;
    uint8_t a2;
    uint8_t a3;
    uint8_t enable;
  };

  ImuMuxSelector(Pins pins, uint8_t sensorCount, bool reverseChannelOrder = false);

  void begin() const;
  void disableAll() const;
  void selectSensor(uint8_t sensorIndex) const;
  uint8_t sensorIndexToMuxChannel(uint8_t sensorIndex) const;

  uint8_t sensorCount() const { return sensorCount_; }
  bool reverseChannelOrder() const { return reverseChannelOrder_; }

 private:
  Pins pins_;
  uint8_t sensorCount_;
  bool reverseChannelOrder_;
};
