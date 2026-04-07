#include "ImuMuxSelector.h"

ImuMuxSelector::ImuMuxSelector(Pins pins, uint8_t sensorCount, bool reverseChannelOrder)
    : pins_(pins), sensorCount_(sensorCount), reverseChannelOrder_(reverseChannelOrder) {}

void ImuMuxSelector::begin() const {
  pinMode(pins_.a0, OUTPUT);
  pinMode(pins_.a1, OUTPUT);
  pinMode(pins_.a2, OUTPUT);
  pinMode(pins_.a3, OUTPUT);
  pinMode(pins_.enable, OUTPUT);
  disableAll();
}

void ImuMuxSelector::disableAll() const {
  digitalWriteFast(pins_.enable, HIGH);
}

uint8_t ImuMuxSelector::sensorIndexToMuxChannel(uint8_t sensorIndex) const {
  if (!reverseChannelOrder_) {
    return sensorIndex;
  }
  return static_cast<uint8_t>((sensorCount_ - 1U) - sensorIndex);
}

void ImuMuxSelector::selectSensor(uint8_t sensorIndex) const {
  const uint8_t muxChannel = sensorIndexToMuxChannel(sensorIndex);
  disableAll();

  digitalWriteFast(pins_.a0, bitRead(muxChannel, 0));
  digitalWriteFast(pins_.a1, bitRead(muxChannel, 1));
  digitalWriteFast(pins_.a2, bitRead(muxChannel, 2));
  digitalWriteFast(pins_.a3, bitRead(muxChannel, 3));

  delayMicroseconds(1);
  digitalWriteFast(pins_.enable, LOW);
  delayMicroseconds(1);
}
