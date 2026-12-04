// Random activity of one simulated radio: every slice changes frequency (within its band) and mode at random
// intervals, the radio keys PTT at random intervals. An interval is uniform between 1 s and the configured
// maximum; a maximum of 0 switches that activity off.

'use strict';

const MIN_INTERVAL_MS = 1000;
const STEP_HZ = 1000;

function randomDelay(maxS, random) {
  const maxMs = Math.max(MIN_INTERVAL_MS, maxS * 1000);
  return MIN_INTERVAL_MS + Math.floor(random() * (maxMs - MIN_INTERVAL_MS + 1));
}

function randomFrequency(band, random) {
  const steps = Math.floor((band.maxHz - band.minHz) / STEP_HZ);
  return band.minHz + Math.floor(random() * (steps + 1)) * STEP_HZ;
}

function pick(list, random) { return list[Math.floor(random() * list.length)]; }

class RandomActivity {
  constructor(radio, bands, random = Math.random) {
    this.radio = radio;
    this.bands = bands;
    this.random = random;
    this.timers = new Set();
    this.config = null;
  }

  // config: { freqMaxS, modeMaxS, pttMaxS, pttHoldMaxS, modes: [...] }
  start(config) {
    this.stop();
    this.config = config;
    this.radio.slices.forEach((_, i) => {
      this.repeat(config.freqMaxS, () => this.hop(i));
      this.repeat(config.modeMaxS, () => this.changeMode(i));
    });
    this.repeat(config.pttMaxS, () => this.keyFor(randomDelay(config.pttHoldMaxS, this.random)));
  }

  stop() {
    this.timers.forEach(clearTimeout);
    this.timers.clear();
  }

  repeat(maxS, action) {
    if (!(maxS > 0)) return;
    const schedule = () => {
      const timer = setTimeout(() => {
        this.timers.delete(timer);
        action();
        schedule();
      }, randomDelay(maxS, this.random));
      this.timers.add(timer);
    };
    schedule();
  }

  hop(index) {
    const slice = this.radio.slices[index];
    const band = slice && this.bands.find(b => b.name === slice.band);
    if (band) this.radio.updateSlice(index, { hz: randomFrequency(band, this.random) });
  }

  changeMode(index) {
    const slice = this.radio.slices[index];
    const others = this.config.modes.filter(m => m !== (slice && slice.mode));
    if (slice && others.length) this.radio.updateSlice(index, { mode: pick(others, this.random) });
  }

  keyFor(holdMs) {
    if (this.radio.transmitting) return;
    this.radio.setPtt(true);
    const timer = setTimeout(() => {
      this.timers.delete(timer);
      if (!this.radio.manualPtt) this.radio.setPtt(false);
    }, holdMs);
    this.timers.add(timer);
  }
}

module.exports = { RandomActivity, randomFrequency, randomDelay, pick };
