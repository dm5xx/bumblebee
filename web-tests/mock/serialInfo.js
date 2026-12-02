const fw = require('./firmware');

// The "info" line the device prints over USB (SerialConfigService::sendInfo). tests/contract.spec.js
// checks that its field names equal the firmware's.
const defaultSerialInfo = {
  type: 'info', version: '1.4.2', hostname: 'bumblebee', authUser: 'admin', network: 'connected', ip: '192.168.1.50',
  mac: 'AA:BB:CC:DD:EE:FF', link: '100 Mbps', dnsServer: '192.168.1.1',
  netConfig: { dhcp: true, ip: '', subnet: '', gateway: '', dns: '' },
  hotSwitchProtect: true,
  flex: { host: '192.168.0.118', port: 4992 },
};

// Which commands reboot the device, taken from the firmware.
module.exports = { defaultSerialInfo, serialReboots: fw.serialReboots, serialCommands: fw.serialCommands };
